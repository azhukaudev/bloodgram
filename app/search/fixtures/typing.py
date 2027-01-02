"""Puts the keys that the lab's original got and what it asked into one list, by its own clock.

text|back|leave|answer <ms> <text or request>- <answer>-
Q <ms> <request>
"""
import sys

OURS = ('3ca42661', '0f8df505', 'bcfb5a72', 'bb6b7f0a', '239a8cad')  # messages.searchGlobal, contacts.search, and for links: contacts.resolveUsername, channels.getChannels, channels.getMessages
keys = [line.split(' ', 2) for line in open(sys.argv[1]).read().split('\n')]
start, out, i = None, [], 0
for line in open(sys.argv[2]):
    kind, ms, what = line.rstrip('\n').split('\t')
    if kind == 'S' and start is None:
        start = int(ms)  # The step that starts the clock.
    elif kind == 'T' or kind == 'S' and what.endswith(' answer'):
        name, _, rest = keys[i]
        assert (name == 'answer') == (kind == 'S'), line
        out.append(f'{name} {int(ms) - start} {rest}')
        i += 1
    elif kind == 'Q' and what.startswith(OURS):
        out.append(f'Q {int(ms) - start} {what}')
    elif kind == 'X':
        sys.exit(f'{int(ms) - start} ms: {what}')  # Then the two did not get the same.
assert i == len(keys)
print('\n'.join(out))
