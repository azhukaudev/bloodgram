// The script that the original puts into the page of a proxy. How to make the file beside it:
//   tools/original td_ui pkg/mac/fixtures/locked.cpp > pkg/mac/fixtures/locked.js
#include "webview/webview_embed.cpp"
#include <cstdio>

int main() {
	const auto script = Webview::MakeRestrictedContent(u"https://proxy.example.com"_q).script;
	fwrite(script.constData(), 1, script.size(), stdout);
}
