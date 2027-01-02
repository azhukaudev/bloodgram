// tools/original td_lang pkg/mac/fixtures/languages.cpp > pkg/mac/fixtures/languages.txt
#include <QtCore/QLocale>
#include <QtCore/QStringList>
#include <cstdio>
int main() {
	for (const auto tag : { "en", "en-US", "en-GB", "de", "de-AT", "ru", "be", "uk", "zh-Hans", "zh-Hant", "zh-Hant-HK", "sr-Latn", "sr", "pt-BR", "pt-PT", "es-419", "ja", "ar", "fa", "he", "nb", "uz-Cyrl", "fr-CA", "pl", "en-PL" }) {
		auto list = QLocale(QString::fromLatin1(tag)).uiLanguages();
		list.sort();
		printf("%s: %s\n", tag, list.join(' ').toUtf8().constData());
	}
	return 0;
}
