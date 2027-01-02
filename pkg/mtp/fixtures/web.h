// The network, the timers and the clock that the original's code gets here instead of Qt's. A file includes this after
// original.h and before the .cpp of the original.
#pragma once

#include "base/call_delayed.h"
#include "base/invoke_queued.h"
#include "base/timer.h"
#include "base/unixtime.h"
#include "base/weak_ptr.h"

#include <QtCore/QCoreApplication>
#include <QtCore/QPointer>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkProxy>
#include <QtNetwork/QNetworkReply>
#include <algorithm>
#include <map>
#include <random>
#include <set>
#include <range/v3/algorithm/shuffle.hpp>

// In the order of their time, and of their start if that is the same.
struct Timers {
	struct Entry {
		int64 at = 0;
		int number = 0;
		Fn<void()> run;
	};
	int64 now = 100000;
	int last = 0;
	std::vector<Entry> list;

	int add(int64 delay, Fn<void()> run) {
		list.push_back({ now + delay, ++last, std::move(run) });
		return last;
	}
	void remove(int number) {
		std::erase_if(list, [&](const Entry &entry) { return entry.number == number; });
	}
};
inline Timers Time;

// What was posted, and objects that are deleted later.
inline void Settle() {
	for (auto i = 0; i != 5; ++i) {
		QCoreApplication::sendPostedEvents();
		QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
	}
}

inline void Wait(int64 ms) {
	const auto end = Time.now + ms;
	while (true) {
		const auto next = std::min_element(Time.list.begin(), Time.list.end(), [](const auto &a, const auto &b) {
			return std::tie(a.at, a.number) < std::tie(b.at, b.number);
		});
		if (next == Time.list.end() || next->at > end) break;
		Time.now = std::max(Time.now, next->at);
		const auto run = std::move(next->run);
		Time.list.erase(next);
		run();
		Settle();
	}
	Time.now = end;
}

namespace scripted_crl {
using crl::time;
using crl::guard;
inline crl::time now() { return Time.now; }
} // namespace scripted_crl

namespace base {

template <typename Guard, typename Callable>
void scripted_delay(crl::time delay, Guard &&object, Callable &&callable) {
	Time.add(delay, crl::guard(std::forward<Guard>(object), std::forward<Callable>(callable)));
}

class ScriptedTimer {
public:
	explicit ScriptedTimer(Fn<void()> callback = nullptr) : _callback(std::move(callback)) {}
	~ScriptedTimer() { cancel(); }
	void setCallback(Fn<void()> callback) { _callback = std::move(callback); }
	void callOnce(crl::time timeout) {
		cancel();
		_number = Time.add(timeout, [=, this] { _number = 0; _callback(); });
	}
	void cancel() { if (_number) Time.remove(base::take(_number)); }
	bool isActive() const { return _number != 0; }

private:
	Fn<void()> _callback;
	int _number = 0;

};

} // namespace base

// The last changes its place first, each with one draw of four bytes.
namespace ranges {

template <typename Iterator, typename Generator>
void scripted_shuffle(Iterator from, Iterator till, Generator &&) {
	for (auto i = int(till - from) - 1; i > 0; --i) {
		uint32 value = 0;
		DrawRandom(reinterpret_cast<uchar*>(&value), sizeof(value));
		std::swap(*(from + i), *(from + (value % uint32(i + 1))));
	}
}
template <typename List, typename Generator>
void scripted_shuffle(List &list, Generator &&generator) {
	scripted_shuffle(list.begin(), list.end(), generator);
}

} // namespace ranges

struct FakeReply;
struct Web {
	std::map<int, FakeReply*> open;
	std::set<int> dropped;
	int last = 0;

	void sayDropped() {
		for (const auto number : base::take(dropped)) printf("cancel %d\n", number);
	}
};
inline Web Requests;

struct FakeReply : QNetworkReply {
	FakeReply(const QNetworkRequest &request, const QByteArray &payload) : number(++Requests.last) {
		Requests.open[number] = this;
		setRequest(request);
		printf("request %d %s\n", number, request.url().toEncoded().constData());
		for (const auto &name : request.rawHeaderList()) {
			printf("| %s: %s\n", name.constData(), request.rawHeader(name).constData());
		}
		if (!payload.isEmpty()) printf("body %s\n", payload.constData());
		open(ReadOnly);
	}
	~FakeReply() {
		if (Requests.open.erase(number)) Requests.dropped.insert(number);
	}
	void abort() override {}
	qint64 bytesAvailable() const override { return data.size() + QIODevice::bytesAvailable(); }
	bool isSequential() const override { return true; }
	qint64 readData(char *to, qint64 size) override {
		const auto count = std::min(size, qint64(data.size()));
		memcpy(to, data.constData(), count);
		data.remove(0, count);
		return count;
	}
	// `date` with a null value is no header.
	void finish(bool ok, const QByteArray &date, const QByteArray &body) {
		Requests.open.erase(number);
		data = body;
		if (!ok) setError(ConnectionRefusedError, "no");
		if (!date.isNull()) setRawHeader("date", date);
		setFinished(true);
		finished();
	}
	int number = 0;
	QByteArray data;
};

struct FakeManager {
	void setProxy(const QNetworkProxy &proxy) { Expects(proxy.type() == QNetworkProxy::NoProxy); }
	QNetworkReply *get(const QNetworkRequest &request) { return new FakeReply(request, {}); }
	QNetworkReply *post(const QNetworkRequest &request, const QByteArray &payload) { return new FakeReply(request, payload); }
};

#define call_delayed scripted_delay
#define crl scripted_crl
#define shuffle scripted_shuffle
#define Timer ScriptedTimer
#define QNetworkAccessManager FakeManager
