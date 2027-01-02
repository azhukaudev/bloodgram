# cli

Command line and control by scripts.

- Milestone M5, 73 abilities, about 8,000 lines in the original
- Needs [advanced](advanced.md), [folders](folders.md), [look](look.md), [notifications](notifications.md)
- Most of it in the original: `core/control/external_control.cpp`, `core/cli/cli_parser.cpp`, `core/control/folders_control.cpp`, `core/cli/cli_output.cpp`, `core/cli/cli_folders.cpp`

## Starting the program

- [ ] Print help about the command line, or about one topic, with --help (M5, `core/cli/cli_options.h:77`)
- [ ] Print the version with --version, with the logo in a colour terminal (M5, `core/cli/cli_options.h:79`)
- [ ] Keep the data in another folder with --workdir DIR (M5, `core/cli/cli_options.h:81`)
- [ ] Use another name of the data with --key NAME (M5, `core/cli/cli_options.h:83`)
- [ ] Set the interface scale with --scale PERCENT (M5, `core/cli/cli_options.h:85`)
- [ ] Start as at the login of the system with --autostart (M5, `core/cli/cli_options.h:91`)
- [ ] Start hidden with --start-in-tray (M5, `core/cli/cli_options.h:93`)
- [ ] Start without installing a downloaded update with --no-update (M5, `core/cli/cli_options.h:95`)
- [ ] Write debug logs with --debug (M5, `core/cli/cli_options.h:87`)
- [ ] Write no log file with --no-log-file (M5, `core/cli/cli_options.h:89`)

## The running program

- [ ] Open files or links from the command line, also in the running program; a mix of both is an error (M5, `core/cli/cli_parser.cpp:389`)
- [ ] Open files after -- even when their names look like options (M5, `core/cli/cli_options.h:122`)
- [ ] Open settings of the running program with --settings (M5, `core/cli/cli_options.h:97`)
- [ ] Quit the running program with --quit (M5, `core/cli/cli_options.h:99`)
- [ ] Check for updates with --check-for-updates and see whether one is ready, downloading or absent (M5, `core/cli/cli_options.h:101`)

## Results and errors

- [ ] Print the result as JSON with --json (M5, `core/cli/cli_options.h:115`)
- [ ] See what is wrong in a command and how to get help (M5, `core/cli/cli_parser.cpp:440`)
- [ ] See an error when a command finds no running program, or one that is not trusted (M5, `core/control/cli_control.cpp:55`)

## Theme and notifications

- [ ] Print the path of the current theme with --theme (M5, `core/cli/cli_theme.cpp:48`)
- [ ] Apply a theme or palette file with --theme apply FILE (M5, `core/cli/cli_parser.cpp:130`)
- [ ] Go back to the standard theme with --theme reset (M5, `core/cli/cli_parser.cpp:119`)
- [ ] Print whether notifications are on with --notifications (M5, `core/cli/cli_notifications.cpp:56`)
- [ ] Turn notifications on, off or over with --notifications enable, disable, toggle (M5, `core/cli/cli_parser.cpp:136`)

## Proxies

- [ ] List proxies with --proxy list (M5, `core/cli/cli_parser.cpp:150`)
- [ ] Print the state of the proxy with --proxy status, also as an exit code for scripts (M5, `core/cli/cli_parser.cpp:172`)
- [ ] Check one proxy or all with --proxy check, with ping and an exit code (M5, `core/cli/cli_parser.cpp:153`)
- [ ] Add a proxy by its link with --proxy add, or from standard input to keep it out of the shell history (M5, `core/cli/cli_parser.cpp:168`)
- [ ] Remove a proxy with --proxy remove (M5, `core/cli/cli_parser.cpp:169`)
- [ ] Use a proxy of the list with --proxy use (M5, `core/cli/cli_parser.cpp:170`)
- [ ] Go to the next proxy with --proxy next (M5, `core/cli/cli_parser.cpp:173`)
- [ ] Turn the proxy on, off or over with --proxy enable, disable, toggle (M5, `core/cli/cli_parser.cpp:174`)
- [ ] Use the proxy of the system with --proxy system (M5, `core/cli/cli_parser.cpp:177`)

## Folders

- [ ] List folders with --folders list, with --full also chat IDs and title entities (M5, `core/cli/cli_folders.cpp:65`)
- [ ] Print one folder with its rules and chats with --folders get (M5, `core/cli/cli_folders.cpp:66`)
- [ ] Print the icons and the limits of folders with --folders icons and limits (M5, `core/cli/cli_folders.cpp:67`)
- [ ] Rename a folder with --folders rename (M5, `core/cli/cli_folders.cpp:68`)
- [ ] Change the icon of a folder with --folders icon (M5, `core/cli/cli_folders.cpp:69`)
- [ ] Change the colour of a folder with --folders color (M5, `core/cli/cli_folders.cpp:70`)
- [ ] Change the order of folders with --folders reorder (M5, `core/cli/cli_folders.cpp:71`)
- [ ] Change one folder by JSON with --folders update (M5, `core/cli/cli_folders.cpp:72`)
- [ ] See what a change of folders would do with --folders plan (M5, `core/cli/cli_folders.cpp:73`)
- [ ] Apply many changes of folders with --folders apply, stopping at the first error (M5, `core/cli/cli_folders.cpp:74`)
- [ ] Give the JSON of folders through standard input (M5, `core/cli/cli_folders.cpp:76`)
- [ ] Choose the account of a folder command with --account ID, needed when several are signed in (M5, `core/cli/cli_options.h:111`)

## Control by local programs

- [ ] Allow control by other local programs in two questions, asked at the first try (M5, `core/control/external_control.cpp:133`)
- [ ] Ask the running program whether it answers (M5, `core/control/external_control.cpp:877`)
- [ ] List the open windows for a local program (M5, `core/control/external_control.cpp:882`)
- [ ] Bring a chosen window forward from a local program (M5, `core/control/external_control.cpp:884`)
- [ ] Go through the open windows from a local program (M5, `core/control/external_control.cpp:886`)
- [ ] List folders for a local program (M5, `core/control/folders_control.cpp:442`)
- [ ] Read one folder from a local program (M5, `core/control/folders_control.cpp:453`)
- [ ] Change one folder from a local program, with an error when Premium is needed for a colour (M5, `core/control/folders_control.cpp:464`)
- [ ] Change the order of folders from a local program; "All chats" moves only with Premium (M5, `core/control/folders_control.cpp:466`)
- [ ] Apply many folder changes at once from a local program (M5, `core/control/folders_control.cpp:550`)
- [ ] See the result of a folder change before a local program makes it (M5, `core/control/folders_control.cpp:475`)
- [ ] See an error when folders changed since a local program read them (M5, `core/control/folders_control.cpp:426`)
- [ ] Turn notifications on or off, switch them or read their state from a local program (M5, `core/control/external_control.cpp:898`)
- [ ] Lock the program from a local program; get an error when there is no passcode (M5, `core/control/external_control.cpp:888`)
- [ ] List the proxies for a local program (M5, `core/control/external_control.cpp:902`)
- [ ] Read the state of the connection and proxy from a local program (M5, `core/control/external_control.cpp:904`)
- [ ] Check whether proxies work from a local program (M5, `core/control/external_control.cpp:906`)
- [ ] Add a proxy by its link from a local program (M5, `core/control/external_control.cpp:909`)
- [ ] Remove a proxy from a local program (M5, `core/control/external_control.cpp:911`)
- [ ] Use a chosen proxy from a local program (M5, `core/control/external_control.cpp:913`)
- [ ] Go to the next proxy from a local program (M5, `core/control/external_control.cpp:915`)
- [ ] Turn the proxy on, off or over from a local program (M5, `core/control/external_control.cpp:917`)
- [ ] Use the proxy of the system from a local program (M5, `core/control/external_control.cpp:925`)
- [ ] Undo with a note in the window what a local program did: proxy added, removed, switched, turned on or off (M5, `core/control/external_control.cpp:612`)
- [ ] Read the current theme from a local program (M5, `core/control/external_control.cpp:927`)
- [ ] Apply a theme file from a local program, with an error when it is too big or broken (M5, `core/control/external_control.cpp:929`)
- [ ] Go back to the standard theme from a local program (M5, `core/control/external_control.cpp:931`)
- [ ] Undo with a note in the window a theme set or reset by a local program (M5, `core/control/external_control.cpp:823`)
- [ ] Check for updates from a local program (M5, `core/control/external_control.cpp:900`)
