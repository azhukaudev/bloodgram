// What Qt calls a file by the end of its name, for `Core::MimeTypeForFile`:
//   tools/original core/mime_type.cpp app/files/fixtures/types.cpp > app/files/types.blood
#include <QtCore/QMap>
#include <QtCore/QMimeDatabase>
#include <cstdio>
int main() {
	const auto db = QMimeDatabase();
	auto all = QMap<QString, QStringList>();
	for (const auto &type : db.allMimeTypes()) {
		for (const auto &end : type.suffixes()) {
			const auto named = db.mimeTypesForFileName("a." + end);
			if (end != end.toLower() || named.isEmpty()) continue;
			auto &ends = all[named.front().name()];
			if (!ends.contains(end)) ends.push_back(end);
		}
	}
	printf("/// The kinds of files with the ends of their names, as Qt has them. Written by `fixtures/types.cpp`.\nnamespace files\n\nconst TYPES: str = \"\"\"\n");
	for (auto i = all.begin(); i != all.end(); ++i) {
		i.value().sort();
		printf("%s %s\n", qPrintable(i.key()), qPrintable(i.value().join(' ')));
	}
	printf("\"\"\"\n");
}
