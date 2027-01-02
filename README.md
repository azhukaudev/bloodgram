![Bloodgram: Same chats. New blood.](docs/banner.jpg)

# Bloodgram

An alternative Telegram client for macOS, written in [Blood](https://github.com/anomalyco/blood). It is unofficial, uses the Telegram API and has an interface of its own.

It is not released yet, so there is nothing to install. [The notes of 0.0.1](docs/versions/0.0.1.md) say what that version will do, and [docs/release.md](docs/release.md) what is missing.

## Build

You need a Mac with Apple silicon and macOS 15 or newer, Xcode with Apple Clang 17 or newer, Blood 0.0.30, and Python 3.10 or newer as `python3`.

```sh
native/build.sh                        # the libraries, from their sources: takes a few minutes the first time
blood build app.main -o bloodgram
./bloodgram --folder /tmp/bloodgram    # this one is for tests
```

Telegram wants each program to have an `api_id` of its own. [docs/bundle.md](docs/bundle.md) says how to get one and make `Bloodgram.app` with it.

[docs/architecture.md](docs/architecture.md) explains the parts, and [AGENTS.md](AGENTS.md) says how we work. `blood test` runs the tests, and `tools/check` everything that has to pass.

## License

GPLv3 or later, with the OpenSSL exception. See [LICENSE](LICENSE) and [LEGAL](LEGAL).
