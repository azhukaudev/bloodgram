#!/bin/bash
# What the original does with random addresses, for address_tests.blood. SEED changes the addresses, COUNT their number.
#   pkg/parse/fixtures/address.sh > pkg/parse/fixtures/address.txt
#
# The functions that read an address stand in files that also draw boxes. This cuts them out of the original, and
# address.cpp runs them with a window that only says what it was asked to do.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
original="${ORIGINAL:-$HOME/.config/bloodgram/lab/oracle/tdesktop}"
sources=$original/Telegram/SourceFiles
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

# cut FILE NAME..: whole functions of the first column. The original names some types from the root, this one must not.
cut() {
    local file=$sources/$1; shift
    for name in "$@"; do
        awk -v name="$name" '
            !on && $0 ~ "^[^ \t/].*[ *&]" name "\\(" && $0 !~ /;$/ { on = 1; found = 1 }
            on { gsub(/::Settings::/, "Settings::"); print }
            on && /^}/ { on = 0 }
            END { if (!found) { print "address.sh: the original has no " name > "/dev/stderr"; exit 1 } }
        ' "$file"
    done
}

{
    cut wallet/wallet_panel.cpp ParseLinkAmount OpenSendGramsLink
} > "$work/wallet.inc"
{
    cut boxes/background_preview_box.cpp IsValidWallPaperSlug BackgroundPreviewBox::Start
} > "$work/paper.inc"
{
    cut boxes/connection_box.cpp ProxyDataFromFields
} > "$work/proxy.inc"
{
    cut inline_bots/bot_attach_web_view.cpp ParseChooseTypes
} > "$work/types.inc"
{
    cut core/local_url_handlers.cpp ShareUrl ConfirmPhone ApplySocksProxy ApplyMtprotoProxy ApplyWebProxy ShowPassportForm ShowPassport \
        ShowWallPaper ParseRequestedAdminRights ParseSharedMediaType SidebarRequested VideoTimestampParam OpenTonConnectQuery ResolveContactToken \
        ResolveUsernameOrPhone ResolvePrivatePost ResolveInvoice ResolvePremiumOffer GetPremiumSource ResolveGetPremium ResolveBoost ResolveTopUp \
        ResolveChatLink ResolveSendGrams ResolveOAuth LocalUrlHandlers
} > "$work/handlers.inc"
{
    cut iv/iv_controller.cpp TonsiteToHttps
    cut core/click_handler_types.cpp DisplayUrlWithUnicodeHost IsVisibleCodePoint DefaultWhitelistedDomains HostInDomains IsTelegramShortLinkHost HiddenUrlRequiresConfirmation
    # The lists of all accounts, of which there are none.
    echo 'static bool HostInAnyWhitelist(const QString &host) { return HostInDomains(host, DefaultWhitelistedDomains()); }'
    cut core/click_handler_types.cpp IsWebAuthTokenPart WithoutWebAuthTokenParams WithoutWebAuthTokenFragmentParams UrlWithoutWebAuthTokens
} > "$work/hosts.inc"
command cp "$here/address.cpp" "$work/address.cpp"
SOURCES=$sources "$here/../../../tools/original" \
    core/local_url_handlers.cpp,td_ui,td_scheme,td_mtproto,td_lang,wallet/wallet_ton_connect_link.cpp,data/data_wall_paper.cpp,data/data_poll.cpp,data/data_peer_id.cpp,passport/passport_form_controller.cpp "$work/address.cpp"
