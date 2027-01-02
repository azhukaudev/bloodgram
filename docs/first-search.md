# The first version of the search

An example for [section.md](section.md): a whole section, with a field, a timer, a request and a list. [What it became](../app/search/search.blood) shows how such a section grows.

```blood
/// Finds people and chats by name on the server (`Api::PeerSearch`).
/// Still to come: the chats that are already here, messages, posts, sponsored chats, a link as the query.
namespace search

pub struct State {
    pub query: str = ""
    pub answers: Map<str, Found> = Map.new<str, Found>()
}
pub struct Found { pub ticket: u64, pub mine: Vec<data.PeerId> = [], pub others: Vec<data.PeerId> = [] }

pub enum Msg {
    Typed { text: str }
    /// The person stopped typing.
    Stopped
    Chosen(data.PeerId)
}
pub enum Then { Found(net.For<tl.contacts.Found>, str) }

/// `kSearchRequestDelay`, in milliseconds
const DELAY: u64 = 900
/// `SearchPeopleLimit`
const LIMIT: i32 = 5
const ROW: f32 = 44.0

pub fn on(mut s: State, mut _d: data.Store, move msg: Msg, mut out: app.Out) {
    match move msg {
        .Typed { text } => {
            s.query = move text
            if s.asked() is .Some(q) { if !s.answers.contains(q) { return out.later("search", DELAY, .Search(out.at, .Stopped)) } }
            out.never("search")
            if s.query.trim().is_empty() { s.clear(mut out) }
        },
        .Stopped => if s.asked() is .Some(q) { if !s.answers.contains(q) {
            let ticket = out.ask(tl.rpc.contacts.Search { q: tl.Str.of(q), limit: LIMIT }) { f => .Search(.Found(f, q.clone())) }
            let _ = s.answers.insert(q, Found { ticket })
        } },
        .Chosen(peer) => {
            out.effects.push(.Show { at: out.at, peer })
            out.never("search")
            s.query = ""
            s.clear(mut out)
        },
    }
}

pub fn got(mut s: State, mut d: data.Store, then: Then, a: net.Answer, mut _out: app.Out) {
    match then { .Found(f, q) => {
        // An error is an empty answer.
        let .Some(x) = (try a.read(f)).ok() else {
            let _ = s.answers.insert(q.clone(), Found { ticket: 0 })
            return
        }
        d.add_people(x.users, x.chats)
        let _ = s.answers.insert(q.clone(), Found { ticket: 0, mine: [data.PeerId.of(p) for p in x.my_results], others: [data.PeerId.of(p) for p in x.results] })
    } }
}

/// What to ask the server about, if anything. Tags are for the search in messages.
fn State.asked(s: State) -> Option<str> {
    let q = s.query.trim()
    if q.is_empty() || q.starts_with("#") || q.starts_with("$") { .None } else { .Some(move q) }
}

fn State.clear(mut s: State, mut out: app.Out) {
    s.answers.for_each { _q, f => out.cancel(f.ticket) }
    s.answers = Map.new<str, Found>()
}

pub fn field(s: State, a: app.State, at: app.At, mut v: ui.View<app.Msg>) {
    v.field("search", lng.dlg_filter.now(a.pack), s.query, ui.FieldSpec { h: .Fixed(44.0) }) { move x => .Search(at, .Typed { text: move x }) }
}

/// Stands where the list of chats is while there is a query.
pub fn draw(s: State, a: app.State, at: app.At, mut v: ui.View<app.Msg>, mut seen: app.Seen) {
    let row = v.style(ui.Style { pad: ui.Insets.xy(12.0, 8.0), hover_bg: .Some(a.look.colors().surface) })
    v.scroll("found", ui.Box { h: .Fill }) { mut v =>
        seen.within(v)
        let .Some(q) = s.asked() else { return }
        let .Some(f) = s.answers.get_view(q) else { return }
        for i in 0..f.mine.len() + f.others.len() {
            let p = if i < f.mine.len() { f.mine[i] } else { f.others[i - f.mine.len()] }
            v.row_ix(p.raw, ui.Box { h: .Fixed(ROW), gap: 8.0, align: .Center, style: row }) { mut v =>
                v.on_click(.Search(at, .Chosen(p)))
                transfer.face(a, at, p, "face", 32.0, mut v, mut seen)
                v.text("name", a.data(at).name(p), ui.StyleId.none())
            }
        }
    }
}
```
