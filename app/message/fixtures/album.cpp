// What `LayoutMediaGroup` and `ScaleGroupMediaGeometry` say, for `album_tests.blood`:
//   tools/original ui/grouped_layout.cpp app/message/fixtures/album.cpp > app/message/fixtures/album.txt
// A line: most, factor in thousandths | the sizes | the places, each with its sides and the same place scaled.
#include "ui/grouped_layout.h"
#include <cstdio>
#include <random>

int main() {
	auto r = std::mt19937(20261231);
	const auto below = [&](int n) { return int(r() % n); };
	const auto shapes = std::vector<QSize>{ { 1280, 853 }, { 853, 1280 }, { 1000, 1000 }, { 1280, 720 }, { 720, 1280 }, { 2560, 900 }, { 300, 1280 } };
	for (auto i = 0; i != 300; ++i) {
		const auto count = 2 + ((i < 160) ? (i % 3) : below(9));
		const auto most = (i % 2) ? 430 : (200 + below(300));
		const auto factor = 300 + below(701);
		auto sizes = std::vector<QSize>();
		for (auto k = 0; k != count; ++k) {
			sizes.push_back(below(3) ? shapes[below(shapes.size())] : QSize(40 + below(1240), 40 + below(1240)));
		}
		std::printf("%d %d |", most, factor);
		for (const auto &s : sizes) std::printf(" %d %d", s.width(), s.height());
		std::printf(" |");
		for (const auto &p : Ui::LayoutMediaGroup(sizes, most, 100, 2)) {
			const auto g = p.geometry, s = Ui::ScaleGroupMediaGeometry(p, factor / 1000., 2);
			const auto side = [&](RectPart x) { return (p.sides & x) ? 1 : 0; };
			std::printf(" %d %d %d %d %d%d%d%d %d %d %d %d", g.x(), g.y(), g.width(), g.height(), side(RectPart::Left), side(RectPart::Top), side(RectPart::Right), side(RectPart::Bottom), s.x(), s.y(), s.width(), s.height());
		}
		std::printf("\n");
	}
}
