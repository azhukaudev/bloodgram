// The image door's reference: the original's own Qt plugins and image_prepare.cpp, as the lab compiled them.
//   tools/original td_ui native/proof/image.cpp install <where>
//   <where> make <folder>
//   <where> read|write|progressive <list> <shard> <shards>
#include "ui/image/image_prepare.h"

#include <QtCore/QBuffer>
#include <QtCore/QtPlugin>
#include <QtGui/QColorSpace>
#include <QtGui/QImage>
#include <QtGui/QImageWriter>

#include "proof.hpp"

#include <jxl/encode.h>

#include <unistd.h>

Q_IMPORT_PLUGIN(QJpegPlugin)
Q_IMPORT_PLUGIN(QWebpPlugin)
Q_IMPORT_PLUGIN(QAVIFPlugin)
Q_IMPORT_PLUGIN(HEIFPlugin)
Q_IMPORT_PLUGIN(QJpegXLPlugin)

namespace {

std::string Hash(const void *data, size_t size) {
	auto sha = Sha();
	sha.add(data, size);
	return sha.hex() + "/" + std::to_string(size);
}

std::string Hash(const QByteArray &data) {
	return Hash(data.constData(), data.size());
}

// What Images::Read gives the original: "<width> <height> <animated>\n", then RGBA.
QByteArray Raw(const std::string &path) {
	const auto file = ReadFile(path);
	const auto read = Images::Read({ .content = QByteArray(file.data(), file.size()) });
	if (read.image.isNull()) return {};
	const auto image = read.image.convertToFormat(QImage::Format_RGBA8888);
	char head[80];
	snprintf(head, sizeof(head), "%d %d %d\n", image.width(), image.height(), read.animated);
	return QByteArray(head) + QByteArray(reinterpret_cast<const char*>(image.constBits()), image.sizeInBytes());
}

void Save(const std::string &path, const QByteArray &data) {
	const auto file = fopen(path.c_str(), "wb");
	fwrite(data.constData(), 1, data.size(), file);
	fclose(file);
}

// "<picture>\t<file for its pixels>", which stays empty if the original does not read the picture.
void Read(const std::string &line) {
	const auto tab = line.find('\t');
	Save(line.substr(tab + 1), Raw(line.substr(0, tab)));
}

// ---- write

const int kDots[][2] = { { 2835, 2835 }, { 3780, 3780 }, { 11811, 5906 }, { 5000, 5000 }, { 1, 100000 } };

QByteArray Saved(const QImage &image, const char *format, int quality, bool progressive) {
	auto result = QByteArray();
	auto buffer = QBuffer(&result);
	auto writer = QImageWriter(&buffer, format);
	writer.setQuality(quality);
	writer.setProgressiveScanWrite(progressive);
	return writer.write(image) ? result : QByteArray();
}

// A JPEG that is sent as it is.
void Progressive(const std::string &path) {
	const auto file = ReadFile(path);
	const auto data = QByteArray(file.data(), file.size());
	const auto again = Images::MakeProgressiveJpeg(data);
	printf("%s progressive %d %s\n", path.c_str(), Images::IsProgressiveJpeg(data), again.isEmpty() ? "no" : Hash(again).c_str());
}

// "<file of pixels>\t<ICC file>"
void Write(const std::string &line) {
	const auto tab = line.find('\t');
	const auto path = line.substr(0, tab);
	const auto file = ReadFile(path), icc = ReadFile(line.substr(tab + 1));
	auto width = 0, height = 0;
	if (sscanf(file.c_str(), "%d %d", &width, &height) != 2) return;
	const auto rgba = QImage(reinterpret_cast<const uchar*>(file.data()) + file.find('\n') + 1, width, height, width * 4, QImage::Format_RGBA8888);
	auto gray = QImage(width, height, QImage::Format_Grayscale8);
	for (auto y = 0; y != height; ++y) {
		for (auto x = 0; x != width; ++x) gray.scanLine(y)[x] = rgba.constScanLine(y)[x * 4];
	}
	const auto name = path.c_str();
	const auto space = QColorSpace::fromIccProfile(QByteArray(icc.data(), icc.size()));
	auto n = 0;
	for (const auto &image : { rgba.convertToFormat(QImage::Format_ARGB32), rgba.convertToFormat(QImage::Format_RGB888), gray }) {
		for (const auto quality : { -1, 0, 1, 50, 87, 90, 91, 100, 120 }) {
			const auto &dots = kDots[n % 5];
			const auto progressive = (n % 3 == 1), profile = (n % 2 == 1), texts = (n % 4 >= 2);
			++n;
			auto now = image.copy();
			now.setDotsPerMeterX(dots[0]);
			now.setDotsPerMeterY(dots[1]);
			if (profile) now.setColorSpace(space);
			if (texts) {
				now.setText("Title", "a picture");
				now.setText("Author", QString::fromUtf8("\xC3\x9Cn\xC3\xAF"));
			}
			printf("%s %d jpeg %d %s\n", name, image.depth(), quality, Hash(Saved(now, "jpeg", quality, progressive)).c_str());
		}
	}
	for (const auto alpha : { false, true }) {
		for (const auto quality : { -1, 0, 50, 99, 100 }) {
			for (const auto profile : { false, true }) {
				auto now = rgba.convertToFormat(alpha ? QImage::Format_ARGB32 : QImage::Format_RGB888);
				if (profile) now.setColorSpace(space);
				printf("%s webp %d %d %d %s\n", name, alpha, quality, profile, Hash(Saved(now, "webp", quality, false)).c_str());
			}
		}
	}
}

// ---- make: the files no tool on this Mac can write

QImage Pattern(QImage::Format format, int width = 64, int height = 48) {
	auto image = QImage(width, height, QImage::Format_RGBA64);
	for (auto y = 0; y != height; ++y) {
		for (auto x = 0; x != width; ++x) {
			image.setPixelColor(x, y, QColor::fromRgba64(x * 65535 / width, y * 65535 / height, (x * 7919 ^ y * 104729) & 0xFFFF, x < width / 2 ? 65535 : y * 1300));
		}
	}
	return image.convertToFormat(format);
}

void Make(const std::string &folder) {
	const auto save = [&](const std::string &name, const QByteArray &data) { Save(folder + "/" + name, data); };
	save("srgb.icc", QColorSpace(QColorSpace::SRgb).iccProfile());
	const auto print = QColorSpace::fromIccProfile([] {
		const auto file = ReadFile("/System/Library/ColorSync/Profiles/Generic CMYK Profile.icc");
		return QByteArray(file.data(), file.size());
	}());
	const std::pair<const char*, QImage::Format> formats[] = {
		{ "rgb8", QImage::Format_RGB32 }, { "rgba8", QImage::Format_ARGB32 }, { "gray8", QImage::Format_Grayscale8 },
		{ "gray16", QImage::Format_Grayscale16 }, { "rgb16", QImage::Format_RGBX64 }, { "rgba16", QImage::Format_RGBA64 },
		{ "half", QImage::Format_RGBX16FPx4 }, { "half-alpha", QImage::Format_RGBA16FPx4 },
		{ "float", QImage::Format_RGBX32FPx4 }, { "float-alpha", QImage::Format_RGBA32FPx4 }, { "cmyk", QImage::Format_CMYK8888 },
	};
	for (const auto &[name, format] : formats) {
		for (const auto quality : { 60, 100 }) {
			for (const auto &[label, space] : std::initializer_list<std::pair<const char*, QColorSpace>>{
				{ "none", QColorSpace() }, { "srgb", QColorSpace(QColorSpace::SRgb) }, { "p3", QColorSpace(QColorSpace::DisplayP3) } }) {
				auto image = Pattern(format, 64, 48);
				image.setColorSpace(format == QImage::Format_CMYK8888 ? print : space);
				save(std::string("jxl-") + name + "-" + label + "-" + std::to_string(quality) + ".jxl", Saved(image, "jxl", quality, false));
			}
		}
	}
	auto described = Pattern(QImage::Format_RGB32, 61, 37);
	described.setText("XML:com.adobe.xmp", "<x:xmpmeta xmlns:x='adobe:ns:meta/'>a picture</x:xmpmeta>");
	described.setText("Description", "made up");
	described.setDotsPerMeterX(11811);
	described.setDotsPerMeterY(11811);
	save("jxl-described.jxl", Saved(described, "jxl", 80, false));
	save("cmyk.jpg", Saved(Pattern(QImage::Format_CMYK8888), "jpeg", 90, false));

	// Turned and animated ones only the library itself can write.
	const auto pixels = Pattern(QImage::Format_RGBA8888, 61, 37).copy();
	for (auto turn = 0; turn != 10; ++turn) {
		const auto encoder = JxlEncoderCreate(nullptr);
		auto info = JxlBasicInfo();
		JxlEncoderInitBasicInfo(&info);
		info.xsize = pixels.width();
		info.ysize = pixels.height();
		info.bits_per_sample = info.alpha_bits = 8;
		info.num_extra_channels = 1;
		info.orientation = (turn >= 1 && turn <= 8) ? JxlOrientation(turn) : JXL_ORIENT_IDENTITY;
		const auto frames = (turn == 0) ? 3 : 1;
		if (turn == 0 || turn == 9) {
			info.have_animation = JXL_TRUE;
			info.animation.tps_numerator = 10;
			info.animation.tps_denominator = 1;
		}
		JxlEncoderSetBasicInfo(encoder, &info);
		auto encoding = JxlColorEncoding();
		JxlColorEncodingSetToSRGB(&encoding, JXL_FALSE);
		JxlEncoderSetColorEncoding(encoder, &encoding);
		const auto settings = JxlEncoderFrameSettingsCreate(encoder, nullptr);
		const auto format = JxlPixelFormat{ 4, JXL_TYPE_UINT8, JXL_NATIVE_ENDIAN, 0 };
		for (auto i = 0; i != frames; ++i) {
			auto header = JxlFrameHeader();
			JxlEncoderInitFrameHeader(&header);
			header.duration = info.have_animation ? 1 : 0;
			JxlEncoderSetFrameHeader(settings, &header);
			const auto frame = i ? pixels.flipped(Qt::Vertical) : pixels;
			JxlEncoderAddImageFrame(settings, &format, frame.constBits(), frame.sizeInBytes());
		}
		JxlEncoderCloseInput(encoder);
		auto out = QByteArray(1 << 20, 0);
		auto next = reinterpret_cast<uint8_t*>(out.data());
		auto left = size_t(out.size());
		if (JxlEncoderProcessOutput(encoder, &next, &left) != JXL_ENC_SUCCESS) {
			fprintf(stderr, "no JPEG XL with turn %d\n", turn);
			exit(2);
		}
		out.resize(out.size() - left);
		save("jxl-turn-" + std::to_string(turn) + ".jxl", out);
		JxlEncoderDestroy(encoder);
	}
}

} // namespace

int main(int argc, char **argv) {
	const auto what = std::string(argc > 2 ? argv[1] : "");
	if (what == "install") {
		execl("/bin/cp", "cp", argv[0], argv[2], nullptr);
		return 1;
	} else if (what == "make") {
		Make(argv[2]);
		return 0;
	} else if (argc != 5) {
		return 2;
	}
	qInstallMessageHandler([](QtMsgType, const QMessageLogContext&, const QString&) {});
	const auto shard = atoi(argv[3]), shards = atoi(argv[4]);
	auto index = 0;
	for (const auto &line : Lines(ReadFile(argv[2]))) {
		if (index++ % shards != shard || line.empty()) continue;
		if (what == "read") Read(line);
		else if (what == "write") Write(line);
		else if (what == "progressive") Progressive(line);
		else return 2;
	}
	return 0;
}
