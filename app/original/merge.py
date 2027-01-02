"""Puts what the lab's original was given and what it asked into one list, by its own clock.

S <ms> <what> <peer> <id> <ids> <for_all> <call> <body>
Q <ms> <request>
"""
import json, pathlib, re, sys

# What app/data asks. All others belong to parts that are not there yet.
OURS = {'updates_getState', 'updates_getDifference', 'updates_getChannelDifference', 'account_getSimBindState', 'messages_getDialogs',
        'messages_getPinnedDialogs', 'messages_getPeerDialogs', 'messages_readHistory', 'channels_readHistory', 'messages_deleteMessages',
        'channels_deleteMessages', 'help_getTermsOfServiceUpdate', 'contacts_getTopPeers', 'messages_getAvailableReactions'}
steps = json.loads(pathlib.Path(sys.argv[1]).read_text())['steps']
folder = pathlib.Path(sys.argv[2])
names = [b.split()[1] for b in re.findall(r'^\{ \w+', (folder / 'requests.txt').read_text(), re.M)]
start, out = None, []
for line in (folder / 'timeline.tsv').read_text().splitlines():
    kind, ms, what = line.split('\t')
    if kind == 'Q':
        name = names.pop(0)
        if name not in OURS: continue
        # The original asks for no chat at all when every entry has to wait. We do not.
        if what == 'fdbc70e415c4b51c00000000': continue
        if start is None: start = int(ms)
        out.append(f'Q {int(ms) - start} {what}')
    elif kind == 'S':
        s = steps[int(what.split()[0])]
        ids = ','.join(map(str, s['ids']))
        out.append(f"S {int(ms) - start} {s['do']} {s['peer'] or '-'} {s['id']} {ids or '-'} {int(s['for_all'])} {s['call'] or '-'} {s['body'] or '-'}")
    else:
        print(f'{int(ms) - start} ms: {what}', file=sys.stderr)
print('\n'.join(out))
