// Writes built_in.txt: the data centres and keys that the original knows before it has asked anybody.
//   tools/original td_mtproto,td_scheme pkg/mtp/fixtures/built_in.cpp > pkg/mtp/fixtures/built_in.txt
#include "original.h"

#include <QtCore/QMutex>
#include <QtCore/QReadWriteLock>
#include "base/bytes.h"
#define private public
#include "mtproto/mtproto_dc_options.h"
#undef private
#include "mtproto/details/mtproto_rsa_public_key.h"

int main() {
	for (const auto environment : { MTP::Environment::Production, MTP::Environment::Test }) {
		const auto options = MTP::DcOptions(environment);
		const auto name = options.isTestMode() ? "test" : "real";
		for (const auto &[dc, list] : options._data) {
			for (const auto &e : list) printf("%s %d %u %s %d %d\n", name, dc, unsigned(e.flags), e.ip.c_str(), e.port, int(e.secret.size()));
		}
		for (const auto &[fingerprint, key] : options._publicKeys) printf("%s key %llu\n", name, (unsigned long long)fingerprint);
	}
}
