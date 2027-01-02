// Run by address.sh, which says how. Every line is an address, what it means and what the click says about it.
#include "base/qthelp_regex.h"
#include "base/qthelp_url.h"
#include "core/application.h"
#include "core/click_handler_types.h"
#include "core/local_url_handlers.h"
#include "data/data_chat_participant_status.h"
#include "data/data_poll.h"
#include "data/data_wall_paper.h"
#include "inline_bots/bot_attach_web_view.h"
#include "main/main_session.h"
#include "mtproto/mtproto_proxy_data.h"
#include "passport/passport_form_controller.h"
#include "settings/settings_type.h"
#include "storage/storage_shared_media.h"
#include "ui/basic_click_handlers.h"
#include "ui/controls/ton_common.h"
#include "ui/toast/toast.h"
#include "wallet/wallet_ton_connect_link.h"
#include "window/window_controller.h"
#include "window/window_session_controller.h"
#include "window/window_session_controller_link_info.h"
#include <QtCore/QFile>
#include <cstdio>
#include <cstdlib>
#include <random>

static QString Said;
static QString Encoded(const QString &text) { return QString::fromLatin1(text.toUtf8().toPercentEncoding()); }
using Fields = std::initializer_list<std::pair<const char*, QString>>;
// Fields that are empty stay out.
static bool Say(const char *kind, Fields fields = {}) {
	Said = QString::fromLatin1(kind);
	for (const auto &[name, value] : fields) if (!value.isEmpty()) Said += ' ' + QString::fromLatin1(name) + '=' + Encoded(value);
	return true;
}
static QString Flag(bool value) { return value ? u"1"_q : QString(); }
static QString Count(int64 value) { return value ? QString::number(value) : QString(); }
static bool IsName(const QString &text) { return qthelp::regex_match(u"^[a-zA-Z0-9\\._]+$"_q, text, {}).valid(); }
static bool IsNumber(const QString &text) { return qthelp::regex_match(u"^[0-9]+$"_q, text, {}).valid(); }

// The window and all that belongs to it, by the names that the original gives them.
namespace Cut {
using namespace qthelp;
using Match = qthelp::RegularExpressionMatch;
constexpr auto kMaxWallPaperSlugLength = 255;
constexpr auto kGetPremiumRefMaxLength = 32;

namespace tr {
struct now_t {} const now;
const auto rich = 0;
template <typename Text> int link(Text) { return 0; }
template <typename Text> int bold(Text) { return 0; }
template <typename ...Args> int lng_credits_enough_link(Args...) { return 0; }
template <typename ...Args> TextWithEntities lng_credits_enough(Args...) { return {}; }
template <typename ...Args> QString lng_contact_link_invalid(Args...) { return u"contact"_q; }
template <typename ...Args> QString lng_wallet_send_link_invalid(Args...) { return u"wallet"_q; }
template <typename ...Args> QString lng_background_bad_link(Args...) { return u"wallpaper"_q; }
} // namespace tr
struct Show {};
struct ConfirmApi { template <typename C> void resolve(C, const QString &phone, const QString &hash) { Say("confirm", { { "phone", phone }, { "hash", hash } }); } };
struct AppConfig { std::vector<QString> startRefPrefixes() const { return { u"_tgr_"_q }; } };
struct Api {
	ConfirmApi confirmPhone() { return {}; }
	template <typename Done, typename Fail> void requestWallPaper(const QString &slug, Done done, Fail) {
		const auto was = slug;
		done(::Data::WallPaper(1));
		Said += " slug=" + Encoded(was);
	}
};
struct Peer { PeerId id; };
struct Item { Peer *from() const { return nullptr; } struct History { Peer *peer; }; History *history() const { return nullptr; } };
struct Owner { Item *message(FullMsgId) { return nullptr; } };
struct Session {
	Api _api; Owner _data; AppConfig _config;
	Api &api() { return _api; }
	Owner &data() { return _data; }
	AppConfig &appConfig() { return _config; }
	PeerId userPeerId() { return {}; }
};
namespace Main { using Cut::Session; inline Show MakeSessionShow(Show show, Session*) { return show; } }
namespace Data { using namespace ::Data; struct Thread; }

namespace Window {
using namespace ::Window;
struct Controller { void activate() {} void showToast(const QString&) {} };
class SessionController : public base::has_weak_ptr {
public:
	Controller _window; Session _session;
	struct Content { template <typename ...Args> bool shareUrl(Args...) const { return true; } } _content;
	Controller &window() { return _window; }
	Session &session() { return _session; }
	Content *content() { return &_content; }
	Show uiShow() { return {}; }
	void showToast(const QString &text) { if (text.startsWith("This link")) Say("unsupported"); else Say("broken", { { "why", text } }); }
	void showToast(const ::Ui::Toast::Config&) {}
	void show(const QString &text) { showToast(text); }
	void show(const ::Data::WallPaper &paper) {
		auto colors = QStringList();
		for (const auto &c : paper.backgroundColors()) colors.push_back(c.name().mid(1));
		Say("wallpaper", { { "colors", colors.join('.') }, { "blur", Flag(paper.isBlurred()) }, { "intensity", QString::number(paper.patternIntensity()) }, { "rotation", Count(paper.gradientRotation()) } });
	}
	void showPassportForm(const Passport::FormRequest &r) {
		Say("passport", { { "bot", Count(r.botId.bare) }, { "scope", r.scope }, { "callback", r.callbackUrl }, { "key", r.publicKey }, { "nonce", r.nonce } });
	}
	void showSettings(::Settings::Type) { Say("page"); }
	void setHighlightControlId(const QString&) {}
	void showPeerByLink(const PeerByLinkInfo &info);
};
template <typename Chosen> void ShowChooseRecipientBox(SessionController*, Chosen) {}
} // namespace Window

static const auto lt_link = 0;
namespace crl { using ::crl::time; template <typename Guard, typename Call> Call guard(Guard, Call call) { return call; } }
namespace Payments {
struct CheckoutProcess { template <typename Done, typename Make> static void Start(Session*, const QString &slug, Done, Make) { Say("invoice", { { "slug", slug } }); } };
inline int ProcessNonPanelPaymentFormFactory(Window::SessionController*) { return 0; }
} // namespace Payments
namespace Settings {
enum class SmallBalanceResult { Already };
struct SmallBalanceDeepLink { QString purpose; };
inline void ShowPremium(Window::SessionController*, const QString &from) { Say("premium", { { "from", from } }); }
inline ::Settings::Type CreditsId() { return {}; }
template <typename Done> void MaybeRequestBalanceIncrease(Show, uint64 stars, SmallBalanceDeepLink link, Done) { Say("topup", { { "stars", QString::number(stars) }, { "purpose", link.purpose } }); }
} // namespace Settings
struct UrlAuthBox { static void ActivateUrl(Show, Session*, const QString &url, const QVariant&) { Say("signin", { { "url", url } }); } };
template <typename ...Args> void ResolveGiftCode(Window::SessionController*, const QString &slug, Args...) { Say("giftcode", { { "slug", slug } }); }

namespace Wallet {
using namespace ::Wallet;
struct Panel { Show uiShow() { return {}; } };
inline Panel *ShowWallet(Session*) { static auto panel = Panel(); Say("sendgrams", { { "nano", u"0"_q } }); return &panel; }
inline void ShowSendToLinkRecipient(Show, const QString &to, int64 nano) { Say("sendgrams", { { "to", to }, { "nano", QString::number(nano) } }); }
inline bool OpenWalletInsteadOfOldBot(Window::SessionController*, const QString&) { return false; }
inline void OpenTonConnectLink(Window::SessionController*, const TonConnectLink &x, std::shared_ptr<::Ui::Show>) {
	Say("connect", { { "kind", QString::number(int(x.kind)) }, { "client", x.clientId }, { "manifest", x.manifestUrl }, { "proof", x.proofPayload ? ('+' + *x.proofPayload) : QString() }, { "trace", x.traceId }, { "back", x.ret } });
}
#include "wallet.inc"
} // namespace Wallet

class BackgroundPreviewBox {
public:
	[[nodiscard]] static bool Start(not_null<Window::SessionController*> controller, const QString &slug, const QMap<QString, QString> &params);
};
template <typename Type> ::Data::WallPaper Box(not_null<Window::SessionController*>, const ::Data::WallPaper &paper) { return paper; }
namespace Ui { using namespace ::Ui; inline QString MakeInformBox(const QString &text) { return text; } }
#include "paper.inc"

using ProxyData = MTP::ProxyData;
// The rest of a web proxy's address belongs to `mtp`.
struct ProxiesBoxController {
	static void ShowApplyConfirmation(Window::SessionController*, ProxyData::Type type, const QMap<QString, QString> &fields);
};
#include "proxy.inc"
void ProxiesBoxController::ShowApplyConfirmation(Window::SessionController*, ProxyData::Type type, const QMap<QString, QString> &fields) {
	const auto web = (type == ProxyData::Type::Web);
	const auto proxy = ProxyDataFromFields(type, fields);
	const auto server = fields.value(u"server"_q);
	Say("proxy", { { "kind", web ? u"web"_q : (type == ProxyData::Type::Mtproto) ? u"mtproto"_q : u"socks"_q },
		{ "server", !web ? proxy.host : server.isEmpty() ? fields.value(u"host"_q) : server }, { "port", Count(proxy.port) }, { "user", web ? QString() : proxy.user },
		{ "password", web ? fields.value(u"secret"_q).replace('+', '-').replace('/', '_') : proxy.password } });
}

struct LocalUrlHandler {
	QString expression;
	Fn<bool(Window::SessionController*, const Match&, const QVariant&)> handler;
};
// What needs no more than the slug.
#define SLUG(Name, kind, field, index) static bool Name(Window::SessionController*, const Match &match, const QVariant&) { return Say(kind, { { field, match->captured(index) } }); }
SLUG(JoinGroupByHash, "invite", "hash", 1)
SLUG(JoinFilterBySlug, "folder", "slug", 1)
SLUG(ShowTheme, "theme", "slug", 1)
SLUG(ShowAiStyle, "style", "slug", 1)
SLUG(SetLanguage, "language", "id", 2)
SLUG(ResolveLoginCode, "logincode", "code", 2)
SLUG(ResolveUniqueGift, "gift", "slug", 1)
SLUG(ResolveGiftAuction, "auction", "slug", 1)
SLUG(ResolveConferenceCall, "call", "slug", 1)
SLUG(HandleUnknown, "unknown", "path", 1)
#undef SLUG
static bool ShowStickerSet(Window::SessionController*, const Match &match, const QVariant&) { return Say((match->captured(1) == "addemoji") ? "emoji" : "stickers", { { "name", match->captured(2) } }); }
static bool ResolveStarsSettings(Window::SessionController*, const Match&, const QVariant&) { return Say("stars"); }
static bool ResolveTonSettings(Window::SessionController*, const Match&, const QVariant&) { return Say("grams"); }
static bool ResolvePremiumMultigift(Window::SessionController*, const Match&, const QVariant&) { return Say("giftpremium"); }
static bool ResolveTestChatTheme(Window::SessionController*, const Match&, const QVariant&) { return false; }
using ::Core::ParseVideoTimestamp;
namespace InlineBots {
using namespace ::InlineBots;
#include "types.inc"
} // namespace InlineBots
#include "handlers.inc"
static std::vector<QString> WhitelistedDomains(const ClickHandlerContext&);
#include "hosts.inc"
static std::vector<QString> WhitelistedDomains(const ClickHandlerContext&) { return DefaultWhitelistedDomains(); }

static QMap<QString, QString> Now;
void Window::SessionController::showPeerByLink(const PeerByLinkInfo &info) {
	if (!info.contactToken.isEmpty()) {
		Say("contact", { { "token", info.contactToken }, { "free", info.noPaidToken } });
		return;
	} else if (!info.chatLinkSlug.isEmpty()) {
		Say("chatlink", { { "slug", info.chatLinkSlug } });
		return;
	}
	const auto name = std::get_if<QString>(&info.usernameOrId);
	const auto id = std::get_if<ChannelId>(&info.usernameOrId);
	// A phone number that is none only leads to an error, so the name counts.
	const auto who = IsNumber(info.phone) ? ('+' + info.phone) : name ? ('@' + *name) : ('#' + QString::number(id->bare));
	const auto post = [](MsgId id) { return Count(std::max(id.bare, int64(0))); };
	auto open = QString(), token = info.startToken;
	switch (info.resolveType) {
	case ResolveType::Default: token = QString(); break;
	case ResolveType::Profile: open = u"profile"_q; token = QString(); break;
	case ResolveType::ChannelDirect: open = u"direct"_q; token = QString(); break;
	case ResolveType::Boost: open = u"boost"_q; token = QString(); break;
	case ResolveType::AddToChannel: open = u"channel"_q; token = QString(); break;
	case ResolveType::BotStart: open = u"start"_q; break;
	case ResolveType::AddToGroup: open = u"group"_q; break;
	case ResolveType::ShareGame: open = u"game"_q; break;
	case ResolveType::BotApp:
		// The original sends a game or the parameter for a group to the app, when the address has one too.
		if (Now.contains(u"game"_q) || Now.contains(u"startgroup"_q)) token = Now.value(u"start"_q).isEmpty() ? Now.value(u"startapp"_q) : Now.value(u"start"_q);
		open = u"app"_q;
		token = info.botAppName + '/' + token;
		break;
	default: open = u"?"_q;
	}
	using R = ChatAdminRight;
	const std::pair<R, const char*> all[] = { { R::ChangeInfo, "ChangeInfo" }, { R::PostMessages, "PostMessages" }, { R::EditMessages, "EditMessages" }, { R::DeleteMessages, "DeleteMessages" }, { R::BanUsers, "BanUsers" },
		{ R::InviteByLinkOrAdd, "InviteUsers" }, { R::ManageTopics, "ManageTopics" }, { R::PinMessages, "PinMessages" }, { R::AddAdmins, "AddAdmins" }, { R::PostStories, "PostStories" }, { R::EditStories, "EditStories" },
		{ R::DeleteStories, "DeleteStories" }, { R::ManageCall, "ManageCalls" }, { R::ManageDirect, "ManageDirect" }, { R::ManageWelcomeMessages, "ManageWelcome" }, { R::Anonymous, "Anonymous" }, { R::Other, "Other" } };
	auto rights = QStringList();
	for (const auto &[right, name] : all) if (info.startAdminRights & right) rights.push_back(name);
	rights.sort();
	using S = ::Storage::SharedMediaType;
	const std::pair<S, const char*> tabs[] = { { S::PhotoVideo, "Media" }, { S::Photo, "Photos" }, { S::Video, "Videos" }, { S::GIF, "Gifs" }, { S::File, "Files" }, { S::MusicFile, "Music" }, { S::Link, "Links" }, { S::RoundVoiceFile, "Voice" }, { S::Poll, "Polls" } };
	auto tab = QString();
	for (const auto &[type, name] : tabs) if (info.sharedMediaTab == type) tab = name;
	const auto comment = std::get_if<CommentId>(&info.repliesInfo);
	const auto thread = std::get_if<ThreadId>(&info.repliesInfo);
	using P = InlineBots::PeerType;
	const auto choose = info.attachBotChooseTypes;
	Say("chat", { { "who", who }, { "open", open }, { "token", token }, { "rights", (open == u"group"_q || open == u"channel"_q) ? rights.join('.') : QString() },
		{ "message", (info.messageId == ShowAtUnreadMsgId) ? QString() : post(info.messageId) }, { "option", QString::fromLatin1(info.pollOption.toHex()) },
		// A comment that is less than one is none.
		{ "comment", comment ? post(comment->id) : QString() }, { "thread", thread ? post(thread->id) : QString() },
		{ "time", info.videoTimestamp ? QString::number(*info.videoTimestamp) : QString() }, { "tab", tab }, { "sidebar", Flag(info.sidebar) },
		{ "story", !info.storyParam.compare(u"live"_q, Qt::CaseInsensitive) ? u"live"_q : post(info.storyParam.toInt()) }, { "album", post(info.storyAlbumId) }, { "gifts", post(info.giftCollectionId) },
		{ "call", info.voicechatHash ? ('+' + *info.voicechatHash) : QString() }, { "text", info.text }, { "free", info.noPaidToken }, { "ref", info.referral }, { "window", Flag(info.historyInNewWindow) },
		{ "attach", info.attachBotUsername }, { "main", Flag(info.attachBotMainOpen) }, { "compact", Flag(info.attachBotMainCompact) }, { "full", Flag(info.botAppFullScreen) },
		{ "menu", info.attachBotToggleCommand ? ('+' + *info.attachBotToggleCommand) : QString() },
		{ "choose", QString((choose & P::User) ? "u" : "") + ((choose & P::Bot) ? "b" : "") + ((choose & P::Group) ? "g" : "") + ((choose & P::Broadcast) ? "c" : "") } });
}
namespace Core {
struct Application { Window::Controller *activeWindow() { return nullptr; } void hideMediaView() {} };
inline Application &App() { static auto app = Application(); return app; }
namespace DeepLinks { using ::Core::DeepLinks::PreviewHandlers; }
} // namespace Core
#include "core/deep_links/deep_links_types.h"
#include "core/deep_links/deep_links_router.h"
#include "core/deep_links/deep_links_router.cpp"

// The pages of the original by its own list, without what they do.
namespace Core::DeepLinks {
static void Read(Router &router, const char *name) {
	auto file = QFile(QString::fromUtf8(getenv("SOURCES")) + "/core/deep_links/deep_links_" + name + ".cpp");
	if (!file.open(QIODevice::ReadOnly)) { fprintf(stderr, "no %s\n", name); exit(1); }
	static const auto Section = QRegularExpression(u"^\\s*u\"([^\"]*)\"_q"_q), Path = QRegularExpression(u"\\.path = (?:QString\\(\\)|u\"([^\"]*)\"_q|(path))"_q), Alias = QRegularExpression(u"AliasTo\\{\\s*u\"([^\"]*)\"_q,\\s*(?:QString\\(\\)|u\"([^\"]*)\"_q)"_q);
	const auto parts = QString::fromUtf8(file.readAll()).split(u"router.add("_q);
	for (auto i = 1; i < parts.size(); ++i) {
		const auto section = Section.match(parts[i]).captured(1);
		const auto path = Path.match(parts[i]);
		const auto alias = Alias.match(parts[i]);
		const auto paths = path.captured(2).isEmpty() ? QStringList{ path.captured(1) } : QStringList{ QString(), u"photo"_q, u"video"_q };
		for (const auto &path : paths) {
			const auto free = parts[i].contains(u".requiresAuth = false"_q);
			auto page = path.isEmpty() ? section : (section + '/' + path);
			if (page == u"settings/experiment"_q || page == u"settings/exp"_q) page = u"settings/experimental"_q;
			const auto show = [=](const Context &ctx) {
				if (page == u"newbot"_q) {
					if (ctx.params.value(u"manager"_q).isEmpty()) return Say("nothing"), Result::Handled;
					Say("newbot", { { "manager", ctx.params.value(u"manager"_q) }, { "username", ctx.params.value(u"username"_q) }, { "name", ctx.params.value(u"name"_q) } });
				} else if (page == u"botinvite"_q) {
					if (ctx.params.value(u"username"_q).isEmpty()) return Say("nothing"), Result::Handled;
					Say("botinvite", { { "username", ctx.params.value(u"username"_q) } });
				} else {
					Say("page", { { "path", page }, { "more", page.endsWith("experimental") ? ctx.path.mid(path.size() + 1).trimmed().toLower() : QString() },
						{ "highlight", ctx.params.value(u"highlight"_q) }, { "open", Flag(ctx.params.value(u"open"_q) == u"1"_q) }, { "free", Flag(free) } });
				}
				return Result::Handled;
			};
			router.add(section, { .path = path, .action = alias.hasMatch() ? Action(AliasTo{ alias.captured(1), alias.captured(2) }) : Action(CodeBlock{ show }), .requiresAuth = !free });
		}
	}
}
void RegisterSettingsHandlers(Router &router) { Read(router, "settings"); }
void RegisterContactsHandlers(Router &router) { Read(router, "contacts"); }
void RegisterChatsHandlers(Router &router) { Read(router, "chats"); }
void RegisterNewHandlers(Router &router) { Read(router, "new"); }
} // namespace Core::DeepLinks

// `Application::openLocalUrl` and `openCustomUrl`
static void Open(const QString &url) {
	auto window = Window::SessionController();
	Say("nothing");
	if (::Core::IsGetPremiumLocalUrl(url)) {
		ResolveGetPremium(&window, regex_match(u"^internal:tme_getpremium(\\?.*)?$"_q, url, RegExOption::CaseInsensitive), {});
		return;
	} else if (url.startsWith(u"tonsite://"_q)) {
		const auto page = TonsiteToHttps(url);
		if (page.isEmpty()) Say("broken", { { "why", "site" } }); else Say("tonsite", { { "address", url }, { "page", page } });
		return;
	} else if (!url.startsWith(u"tg://"_q, Qt::CaseInsensitive)) {
		Say("other", { { "url", url } });
		return;
	}
	const auto command = url.mid(5);
	Now = url_parse_params(command.mid(command.indexOf('?') + 1), UrlParamNameTransform::ToLower);
	if (Core::DeepLinks::Router::Instance().tryHandle(&window, command, {})) {
		return;
	}
	for (const auto &[expression, handler] : LocalUrlHandlers()) {
		const auto match = regex_match(expression, command.mid(0, 8192), RegExOption::CaseInsensitive);
		if (match) {
			if (!handler(&window, match, {})) { if (!Said.startsWith(u"broken"_q)) Say("nothing"); }
			else if (expression.startsWith(u"^msg_url"_q)) {
				const auto params = url_parse_params(match->captured(1), UrlParamNameTransform::ToLower);
				Say("share", { { "url", params.value(u"url"_q) }, { "text", params.value(u"text"_q) } });
			} else if (expression.startsWith(u"^boost"_q)) {
				// The original asks the server for a channel that cannot be.
				const auto who = QUrl::fromPercentEncoding(Said.section(' ', 1, 1).mid(4).toLatin1());
				if (who == u"#0"_q || (who.startsWith('@') && !IsName(who.mid(1)))) Say("nothing"); else Say("boost", { { "who", who } });
			}
			return;
		}
	}
}
} // namespace Cut

int main() {
	const auto seed = getenv("SEED"), count = getenv("COUNT");
	auto random = std::mt19937(seed ? atoi(seed) : 1);
	const auto pick = [&](const auto &list) { return QString::fromUtf8(list[random() % std::size(list)]); };
	const auto one = [&](int of) { return !(random() % of); };

	const char *sites[] = { "t.me/", "t.me/", "https://t.me/", "https://t.me/", "http://telegram.me/", "HTTPS://T.ME/", "www.telegram.dog/", "https://www.t.me/", "telegram.dog/" };
	const char *hosts[] = { "durov.t.me", "https://name_1.t.me/", "www.t.me", "a.t.me/", "http://Some_Bot.T.ME", "getpremium.t.me/", "boost.t.me/", "bg.t.me/", "site.ton", "https://a.b.ton/x?y=1", "x-y.ton/", "a.tonic/", "http://me@a.ton/", "example.com/", "https://telegram.org/", "t.me", "https://t.me.com/x", "t.me//", "tel:+123" };
	const char *paths[] = { "durov", "durov", "Some_Bot", "a.b", "42", "durov/42", "durov/42/", "durov/1/2", "durov/app", "durov/app-1/", "s/durov", "S/durov", "durov/s/12", "durov/s/live", "durov/a/3", "durov/c/4/", "durov/x/4", "durov/1/2/3", "c/123", "c/123/45", "c/123/4/5", "c/-100/7/", "c/durov/5", "c/0/1", "c/",
		"boost", "boost/durov", "boost/", "Boost/x", "+123456", "+123abc", "+AbC_-1", "%20AbC", "joinchat/AbC-1", "joinchat/", "addlist/x-Y.1", "addstickers/Cats_1", "addstickers/a-b", "addemoji/Cats", "addtheme/x.y", "addtheme/a-b", "addstyle/abc", "setlanguage/pt-br", "setlanguage/", "share/url", "share/url/", "share/", "confirmphone", "confirmphone/", "iv", "iv/", "socks", "proxy", "proxy/", "webproxy",
		"invoice/Ab-1", "$Ab_1", "$", "invoice/", "bg/ff0000", "bg/FF0000-00ff00", "bg/ff0000~00ff00~0000ff", "bg/ff0000-00ff00-0000ff", "bg/ff0000~00ff00~0000ff~ffffff", "bg/abc.d_e-F", "bg/ff000", "bg/", "m/abc-1", "nft/Gift-12", "auction/Gift", "call/abc", "sendgrams", "sendgrams/", "Sendgrams/x", "newbot/Manager", "newbot/Manager/", "newbot/Manager/new_bot", "newbot/", "botinvite/Some_bot", "botinvite/Some_bot/", "getpremium", "getpremium/", "GetPremium/x", "getpremiumx", "contact/a%2Bb", "contact/a+b", "contact/", "contact/%D0%BF:1",
		"giftcode/abc", "oauth", "telegrampassport", "login/12345", "durov%2F1", "дуров", "sendgrams/start", "tonconnect" };
	const char *commands[] = { "resolve", "resolve", "resolve", "resolve", "resolve/", "RESOLVE", "privatepost", "privatepost", "join", "addlist", "addstickers", "addemoji", "addtheme", "addstyle", "setlanguage", "setlanguage/", "msg_url", "confirmphone", "socks", "proxy", "webproxy", "passport", "bg", "bg/", "contact", "contact/", "test_chat_theme", "invoice", "premium_offer", "premium_offer/", "premium_multigift", "login", "boost", "message", "stars_topup", "nft", "stargift_auction", "call", "stars", "stars/", "ton", "grams", "sendgrams", "sendgrams/", "oauth", "unknown", "unknown/path", "", "/", "resolve//", "resolvex", "newbot", "botinvite", "post", "post/photo", "new/group", "contacts/search", "settings",
		"settings/devices", "settings/Privacy", "settings/privacy/blocked", "settings/themes/x/y", "settings/experimental/Some-Key", "settings/exp", "settings/nothing", "/settings/language/", " settings/folders ", "settings/chat/browser", "settings/edit", "settings/phone_privacy", "settings/faq", "new", "chats", "chats/edit", "contacts/new", "version", "messages" };
	// Names of parameters with values that fit.
	const std::vector<std::vector<const char*>> params = {
		{ "domain", "durov", "Some_Bot", "a b", "s", "oauth", "telegrampassport", "giftcode", "sendgrams", "SendGrams", "a.b", "", "дуров", "boost" }, { "domain", "durov", "Some_Bot" }, { "phone", "123456", "+123", "12a", "", "0" }, { "post", "42", "-3", "0", "+5", " 7", "7 ", "2147483647", "2147483648", "x", "" }, { "topic", "5", "0", "-1", "x" }, { "thread", "6", "-6", "0" }, { "comment", "9", "-9", "0", "x" },
		{ "single", "" }, { "t", "90", "90s", "1h2m3s", "1m", "2h", "1h30", "s", "0", "-5", "99999999999s", "600000h", "1H", "m5", "1s2m", "+7" }, { "tab", "media", "Photos", "videos", "gifs", "files", "music", "links", "VOICE", "polls", "x" }, { "sidebar", "", "0", "false", "False", "1", "x" }, { "option", "YWJj", "YQ", "YQ==", "a-b_c", "", "Y%2BQ/", "%D0%BF" },
		{ "story", "5", "live", "LIVE", "0", "x" }, { "album", "3", "0", "-1" }, { "collection", "4", "x" }, { "start", "abc", "", "_tgr_ref1", "a b" }, { "start", "abc", "_tgr_ref1" }, { "startgroup", "abc", "", "1" }, { "startchannel", "", "x" }, { "admin", "change_info+post_messages", "anonymous manage_chat", "invite_users%20pin_messages+x+pin_messages", "promote_members", "post_stories+edit_stories+delete_stories", "manage_video_chats+restrict_members+delete_messages+edit_messages", "manage_topics+manage_direct_messages+manage_welcome_messages", "" },
		{ "game", "chess", "a-b", "" }, { "direct", "", "1" }, { "boost", "", "1" }, { "profile", "", "x" }, { "startapp", "abc", "", "tonconnect-v__2", "tonconnect-v__3", "tonconnect-v__2-id__0123456789abcdef0123456789ABCDEF0123456789abcdef0123456789abcdef-ret__back", "tonconnect-" }, { "appname", "app", "a-b", "" }, { "attach", "Wallet_bot", "" }, { "startattach", "", "x y" }, { "choose", "users+bots", "groups channels", "users", "x", "" }, { "mode", "compact", "fullscreen", "blur", "blur+motion", "motion blur", "Blur" },
		{ "livestream", "", "h1" }, { "videochat", "", "h2" }, { "voicechat", "h3" }, { "text", "Hello+there%21", "%D0%BF%FF%00", "a%0Ab", "%E2%82", "100%", "" }, { "free", "t0k" }, { "ref", "abc", "A_9", "a-b", "abcdefghijabcdefghijabcdefghijabcd", "" }, { "tdesktop_target", "blank", "self" },
		{ "channel", "123", "0", "-5", "x", "18446744073709551616", "+9" }, { "c", "77", "x", "" }, { "invite", "AbC-1", "a/b", "" }, { "slug", "abc-1.D", "ff0000", "ff0000~00ff00", "ff0000-00ff00", "ff0000~00ff00~0000ff~123456", "x_y", "", "a b", "дом" }, { "slug", "abc", "a-b" }, { "set", "Cats_1", "a-b", "" }, { "lang", "pt-br", "", "x y" }, { "code", "12345", "12a", "" }, { "token", "abc", "a+b%2Bc", "", "дом" },
		{ "url", "https://a.b/?x=1%26y=2", "@bot x", " @bot", "%EF%BF%BC@x", "%C2%A0%E2%80%89@x", "a", "" }, { "hash", "h4sh", "" }, { "server", "1.2.3.4", "a.b", "" }, { "host", "w.x/y" }, { "port", "443", "x", "-1", "4294967296", "0", "4294967295" }, { "user", "u" }, { "pass", "p+w" }, { "secret", "dd00+/", "ee%2B%2F" },
		{ "bot_id", "543260180", "x" }, { "scope", "{\"v\":1}", "id_document", "" }, { "callback_url", "https://telegram.org/", "http://a.co/x", "telegram.org", "tg://x", "ftp://a.com", "x y", "" }, { "public_key", "KEY+1" }, { "nonce", "n1" }, { "payload", "p1" },
		{ "color", "ff0000", "zz0000", "" }, { "gradient", "ff0000-00ff00", "" }, { "bg_color", "00ff00", "x" }, { "intensity", "40", "-100", "-101", "101", "100", "x", "" }, { "rotation", "45", "50", "359", "-5", "x" }, { "balance", "50", "0", "9999999", "x" }, { "purpose", "sub s" }, { "to", "UQabc", "a.ton", "" }, { "amount", "1", "1.5", "0.000000001", "1.0000000001", "1.0000000010", "1,5", ".5", "9223372036", "9223372037", "0", "", "٣" },
		{ "manager", "M_bot", "" }, { "username", "new_bot", "" }, { "name", "My+Bot", "" }, { "highlight", "edit/name", "" }, { "open", "1", "0" }, { "lang", "en" },
	};
	const char *requests[] = { R"({"manifestUrl":"https://a.b/m.json","items":[{"name":"ton_addr"}]})", R"({"manifestUrl":"https://a.b/m.json","items":[{"name":"ton_addr"},{"name":"ton_proof","payload":"p1"},{"name":"ton_proof","payload":"p2"}]})", R"({"manifestUrl":"http://a.b/","items":[{"name":"ton_addr"}]})", R"({"manifestUrl":"https://u@a.b/","items":[{"name":"ton_addr"}]})",
		R"({"items":[{"name":"ton_addr"}]})", R"({"manifestUrl":"https://a.b","items":[]})", R"({"manifestUrl":"https://a.b","items":{"name":"ton_addr"}})", R"({"manifestUrl":"https://a.b"})", R"({"manifestUrl":"https://a.b","items":[{"name":"ton_proof","payload":5},{"name":"ton_addr"}]})", R"({"manifestUrl":"https://a.b","items":[7,{"name":3},{"name":"ton_addr"}]})",
		R"({"manifestUrl":7,"items":[{"name":"ton_addr"}]})", R"({"manifestUrl":"https://a.b","items":[{"name":"ton_addr"}]} x)", R"([1])", "{", "", R"({"manifestUrl":"https://\u0061.b","items":[{"name":"ton_addr"},{"name":"ton_proof"}]})", R"({ "x" : [ { } , null , 1.5e3 ] , "manifestUrl" : "https://a.b" , "items" : [ { "name" : "ton_addr" , "more" : true } ] })" };
	const char *signs[] = { "?", "?", "#", "&", "&", "=", "/", "/", ".", "-", "_", "%", "+", "~", "$", ":", "@", "é", "%0A", "a", "1", "%2F", ";", "|", "A" };
	const auto query = [&] {
		auto result = QString();
		for (auto n = one(3) ? random() % 9 : random() % 3; n > 0; --n) {
			const auto &list = params[random() % params.size()];
			auto name = QString::fromUtf8(list[0]);
			if (one(12)) name = name.toUpper();
			if (!result.isEmpty()) result += '&';
			result += name;
			if (list.size() > 1) {
				const auto value = QString::fromUtf8(list[1 + random() % (list.size() - 1)]);
				if (!value.isEmpty() || one(2)) result += '=' + value;
			}
		}
		return result;
	};
	for (auto i = 0; i != (count ? atoi(count) : 1500); ++i) {
		auto url = QString();
		const auto what = random() % 20;
		const auto &own = params[random() % params.size()];
		if (what < 8) {
			url = pick(sites) + pick(paths);
		} else if (what < 9) {
			url = pick(hosts) + (one(2) ? pick(paths) : QString());
		} else if (what < 10) {
			auto parts = QStringList();
			if (!one(8)) parts.push_back(one(8) ? "v=3" : "v=2");
			if (!one(8)) parts.push_back(one(8) ? "id=12" : "id=0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef");
			if (!one(4)) parts.push_back("r=" + QString::fromLatin1(pick(requests).toUtf8().toPercentEncoding()));
			if (one(3)) parts.push_back("ret=" + QString(one(2) ? "none" : "https%3A%2F%2Fa.b%2F%3Fx%3D1"));
			if (one(3)) parts.push_back(QString("trace_id=") + (one(3) ? "x" : "01234567-89ab-cdef-0123-456789abcdef"));
			if (one(5)) parts.push_back(query());
			url = QString(one(6) ? "TC://" : "tc://") + (one(4) ? "x" : "") + '?' + parts.join('&');
		} else {
			url = QString(one(8) ? "TG://" : "tg://") + pick(commands);
		}
		if (what < 9 || what > 9) {
			auto more = query();
			// The parameter that a command waits for comes first.
			const std::pair<const char*, const char*> first[] = { { "join", "invite=AbC-1" }, { "addlist", "slug=x-Y.1" }, { "addst", "set=Cats_1" }, { "addemoji", "set=Cats" }, { "addtheme", "slug=x.y" }, { "addstyle", "slug=x" }, { "setlanguage", "lang=en" }, { "message", "slug=a-b" }, { "nft", "slug=G-1" }, { "stargift", "slug=G" }, { "call", "slug=c" }, { "login", "code=123" }, { "resolve", "domain=durov" }, { "privatepost", "channel=12" }, { "oauth", "token=x" }, { "msg_url", "url=a" }, { "contact", "token=t" } };
			if (what > 9 && !one(4)) for (const auto &[start, value] : first) if (url.mid(5).startsWith(QString(start), Qt::CaseInsensitive)) { more = QString(value) + (more.isEmpty() ? "" : "&") + more; break; }
			if (!more.isEmpty() || one(6)) url += (one(12) ? "/?" : "?") + more;
		}
		if (one(12)) url += one(2) ? "#" : "#x=1&y";
		if (one(4)) for (auto n = 1 + random() % 2; n > 0; --n) {
			const auto at = random() % (url.size() + 1);
			const auto kind = random() % 3;
			if (kind == 0) url.insert(at, pick(signs)); else if (at < url.size() && !url[at].isSurrogate()) { if (kind == 1) url.remove(at, 1); else url.replace(at, 1, pick(signs)); }
		}
		url = QString::fromUtf8(url.trimmed().toUtf8());
		// Bloodgram reads these as "/s/5" and "/s/live". The original opens the chat alone.
		static const auto Capitals = QRegularExpression(u"/([SAC]/(\\d+|(?i)live)|s/(?!live)(?i)live)(/|\\?|$)"_q);
		// Qt makes some byte of "%x!", which the rest of the world leaves as it is.
		static const auto Broken = QRegularExpression(u"%(?![0-9A-Fa-f]{2}).."_q);
		// `$` of a pattern also matches before the last line break, and "t.me?to=a.ton" becomes the site "t.me".
		// Qt takes a line break inside a text of JSON.
		static const auto Line = QRegularExpression(u"%0A(&|#|$)|r=%7B[^&]*%0A"_q), Site = QRegularExpression(u"^(https?://)?[^/]*[?#][^/]*\\.ton(/|$)"_q, QRegularExpression::CaseInsensitiveOption);
		if (Capitals.match(url).hasMatch() || Broken.match(url).hasMatch() || Line.match(url).hasMatch() || Site.match(url).hasMatch()) { --i; continue; }
		const auto local = ::Core::TryConvertUrlToLocal(url);
		Cut::Open(local);
		printf("address\t%s\t%s\t%d%d\n", Encoded(url).toLatin1().constData(), Said.toUtf8().constData(), ::Core::InternalPassportOrOAuthLink(local) ? 1 : 0, ::Core::IsMiniAppUrl(url) ? 1 : 0);
	}

	// Names of sites: what is marked in them, how they are shown, and whether to ask.
	const char *names[] = { "telegram", "apple", "аррӏе", "теlegram", "пример", "ёж", "xn--e1afmkfd", "xn--80ak6aa92e", "παράδειγμα", "例え", "テスト", "ﬁ", "é", "münchen", "straße", "a-b", "a_b", "1", "٣", "한국", "մի", "אב", "a\xcc\x81", "ใ", "t", "www", "🙂", "𝗮", "x\xe2\x80\x8dy" };
	const char *ends[] = { "com", "com", "org", "me", "рф", "рф", "ею", "中国", "xn--p1ai", "ελ", "한국", "1", "é", "COM", "სა", "ไทย", "" };
	const char *starts[] = { "", "https://", "http://", "HTTPS://", "ftp://", "sftp://", "tg://", "user@", "https://user@" };
	const char *tails[] = { "", "/", "/пример", ":80", ":80/x", "?a", "#б", "/a.рф" };
	for (auto i = 0; i != (count ? atoi(count) : 1500) / 3; ++i) {
		auto host = pick(names);
		for (auto n = random() % 3; n > 0; --n) host += (one(6) ? pick(names) : QString()) + '.' + pick(names);
		if (!one(8)) host += '.' + pick(ends);
		const auto url = pick(starts) + host + pick(tails);
		printf("marks\t%s\t", Encoded(url).toLatin1().constData());
		for (const auto &range : UrlClickHandler::SuspiciousRanges(url)) {
			const auto from = url.left(range.from).toUtf8().size();
			printf("%d %d,", int(from), int(from + url.mid(range.from, range.length).toUtf8().size()));
		}
		printf("\n");
	}
	for (auto i = 0; i != (count ? atoi(count) : 1500) / 5; ++i) {
		const auto url = u"https://"_q + (one(3) ? u"www."_q : QString()) + pick(names) + (one(2) ? '.' + pick(names) : QString()) + '.' + pick(ends) + (one(3) ? u":81/"_q : u"/"_q);
		const auto parsed = QUrl(url);
		// Addresses of t.me are not for the browser, and that refuses a name that ends in a number.
		static const auto Number = QRegularExpression(u"[./]1\\.?[:/]"_q);
		if (!parsed.isValid() || url.contains(u"t.me"_q) || Number.match(url).hasMatch()) continue;
		// As in `HiddenUrlClickHandler::Open`.
		const auto displayed = Cut::DisplayUrlWithUnicodeHost(parsed);
		const auto suspicious = UrlClickHandler::SuspiciousRanges(displayed);
		const auto visible = ranges::all_of(suspicious, [&](const auto &range) { return ranges::all_of(displayed.mid(range.from, range.length).toUcs4(), Cut::IsVisibleCodePoint); });
		printf("shown\t%s\t%s %d\n", Encoded(url).toLatin1().constData(), Encoded(visible ? displayed : QString::fromUtf8(parsed.toEncoded())).toLatin1().constData(), visible ? int(suspicious.size()) : 0);
	}
	const char *logged[] = { "https://web.telegram.org", "https://graph.org", "http://telegram.org.", "https://a.fragment.com", "https://example.com", "https://xtelegram.org", "HTTPS://TELEGRAM.ORG", "https://user@web.telegram.org:81" };
	const char *login[] = { "tgWebAuthToken", "tgwebauthuserid", "TGWEBAUTH", "tgWebAut", "autologin_token", "Autologin_Token", "autologin_tokens", "xautologin_token", "%74gWebAuthToken", "%2574gWebAuthToken", "%252574gWebAuth", "%25252574gWebAuth", "%2525252574gWebAuth", "?tgWebAuthToken", "??autologin_token", "%3Fautologin_token", "autologin%5Ftoken", "%20autologin_token", "a", "b", "", "/k/" };
	for (auto i = 0; i != (count ? atoi(count) : 1500) / 5; ++i) {
		const auto list = [&] {
			auto result = QString();
			for (auto n = random() % 4; n > 0; --n) result += pick(login) + (one(4) ? "" : one(3) ? "=tgWebAuthToken=1?x" : "=1") + (n > 1 ? (one(8) ? "?" : one(8) ? ";" : "&") : "");
			return result;
		};
		auto url = pick(logged) + (one(3) ? "" : "/k/");
		if (one(2)) url += '?' + list();
		if (one(2)) url += '#' + (one(3) ? u"/k/?"_q : QString()) + list();
		printf("login\t%s\t%s\n", Encoded(url).toLatin1().constData(), Encoded(Cut::UrlWithoutWebAuthTokens(url)).toLatin1().constData());
	}
	const char *trusted[] = { "t.me", "telegram.org", "TELEGRA.ph", "a.telegram.org", "xtelegram.org", "x.t.me", "telegram.dog", "fragment.com", "fragment.com.x.y", "graph.org", "org", "te.legra.ph", "legra.ph", "a.b" };
	for (const auto host : trusted) {
		const auto url = u"https://"_q + host + "/x";
		printf("asks\t%s\t%d\n", url.toLatin1().constData(), Cut::HiddenUrlRequiresConfirmation(QUrl(url), {}) ? 1 : 0);
	}
}
