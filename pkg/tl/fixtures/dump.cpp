// A packet and its text in the log: the bytes as hexadecimal digits, then what DumpToText says.
//   tools/original td_scheme,mtproto/details/mtproto_dump_to_text.cpp pkg/tl/fixtures/dump.cpp > pkg/tl/fixtures/dump.txt
#include "scheme.h"
#include "mtproto/details/mtproto_dump_to_text.h"

#include <cstdio>

int main() {
	auto body = mtpBuffer();
	MTPInvokeWithLayer<MTPmessages_GetHistory>(MTP_int(200), MTPmessages_GetHistory(
		MTP_inputPeerUser(MTP_long(1), MTP_long(-1)), MTP_int(-5), MTP_int(0), MTP_int(0), MTP_int(20), MTP_int(0), MTP_int(0), MTP_long(0)
	)).write(body);
	auto user = mtpBuffer();
	MTPUser(MTP_user(MTP_flags(MTPDuser::Flag::f_self | MTPDuser::Flag::f_first_name | MTPDuser::Flag::f_close_friend | MTPDuser::Flag::f_usernames),
		MTP_long(7), MTPlong(), MTP_string("a \"b\" \\\n\xD0\xB9"), MTPstring(), MTPstring(), MTPstring(), MTPUserProfilePhoto(), MTPUserStatus(),
		MTPint(), MTPVector<MTPRestrictionReason>(), MTPstring(), MTPstring(), MTPEmojiStatus(),
		MTP_vector<MTPUsername>(1, MTP_username(MTP_flags(0), MTP_string("\xFF\x01"))),
		MTPRecentStory(), MTPPeerColor(), MTPPeerColor(), MTPint(), MTPlong(), MTPlong(), MTPlong())).write(user);
	auto packet = mtpBuffer{ 1, 0, 1, 0, mtpPrime(mtpc_msg_container), 3 };
	const auto add = [&](const mtpBuffer &data) {
		packet << 5 << 0 << 3 << int(data.size() * 4);
		packet += data;
	};
	add(body);
	add(user);
	add({ 0x12345678 });
	for (const auto x : packet) for (auto i = 0; i != 4; ++i) printf("%02x", (uint32(x) >> (i * 8)) & 255);
	const mtpPrime *from = packet.constData();
	printf("\n%s", MTP::details::DumpToText(from, from + packet.size()).toUtf8().constData());
}
