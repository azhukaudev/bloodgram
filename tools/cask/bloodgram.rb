cask "bloodgram" do
  version "VERSION"
  sha256 "SHA256"

  url "https://github.com/azhukaudev/bloodgram/releases/download/v#{version}/Bloodgram-#{version}.zip"
  name "Bloodgram"
  desc "Unofficial Telegram client"
  homepage "https://github.com/azhukaudev/bloodgram"

  depends_on arch: :arm64
  depends_on macos: :sequoia

  app "Bloodgram.app"

  uninstall quit: "io.github.bloodgram.app"

  zap trash: [
    "~/Library/Application Support/Bloodgram",
    "~/Library/Caches/io.github.bloodgram.app",
    "~/Library/HTTPStorages/io.github.bloodgram.app",
    "~/Library/Logs/Bloodgram",
    "~/Library/Preferences/io.github.bloodgram.app.plist",
    "~/Library/Saved Application State/io.github.bloodgram.app.savedState",
    "~/Library/WebKit/io.github.bloodgram.app",
  ]

  caveats <<~EOS
    Apple does not know who made Bloodgram, so macOS stops its first start:
      1. Open Bloodgram, and close the message.
      2. Open System Settings, Privacy & Security.
      3. Click "Open Anyway" next to Bloodgram.
  EOS
end
