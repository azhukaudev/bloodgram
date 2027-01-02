// What the original makes of the tiny picture in a message.
//   tools/original td_ui pkg/parts/pictures/fixtures/tiny.cpp $PWD/pkg/parts/pictures/fixtures/tiny.bin > pkg/parts/pictures/fixtures/tiny.jpg
#include "ui/image/image_prepare.h"

#include <QtCore/QFile>

#include <cstdio>

int main(int, char **arguments) {
	auto file = QFile(QString::fromUtf8(arguments[1]));
	if (!file.open(QIODevice::ReadOnly)) {
		return 1;
	}
	const auto bytes = Images::ExpandInlineBytes(file.readAll());
	fwrite(bytes.constData(), 1, size_t(bytes.size()), stdout);
}
