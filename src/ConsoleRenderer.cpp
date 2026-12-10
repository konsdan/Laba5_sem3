#include "ConsoleRenderer.hpp"

#include "Biome.hpp"

namespace {

// перебирает все биомы и печатает строку легенды для каждого
void print_biome_row(std::ostream& out, Biome biome);

}  // namespace

namespace {

void print_biome_row(std::ostream& out, Biome biome) {
  // печатает одну строку легенды для биома
  out << "  " << BiomeUtils::symbol(biome)
      << "  " << BiomeUtils::name(biome)
      << (BiomeUtils::is_water(biome) ? "  (water)" : "")
      << '\n';
}

}  // namespace

ConsoleRenderer::ConsoleRenderer(std::ostream& out) : out_(out) {}

void ConsoleRenderer::render(const WorldMap& map) const {
  // печатает карту построчно и легенду под ней
  for (std::size_t y = 0; y < map.height(); ++y) {
    for (std::size_t x = 0; x < map.width(); ++x) {
      out_ << BiomeUtils::symbol(map.at(x, y).biome);
    }
    out_ << '\n';
  }
  out_ << '\n';
  print_legend();
}

void ConsoleRenderer::print_legend() const {
  // печатает легенду по всем биомам
  out_ << "legend:\n";
  for (std::size_t i = 0; i < static_cast<std::size_t>(Biome::Count); ++i) {
    print_biome_row(out_, static_cast<Biome>(i));
  }
}