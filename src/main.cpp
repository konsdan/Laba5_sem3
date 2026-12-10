#include <exception>
#include <iostream>
#include <memory>

#include "ConsoleRenderer.hpp"
#include "ConsoleUI.hpp"
#include "MapGenerator.hpp"
#include "PerlinNoise2D.hpp"
#include "WorldMap.hpp"

namespace {

// создаёт и возвращает уникальный указатель на стратегию шума по seed
std::unique_ptr<IPerlinNoise> make_noise(std::uint32_t seed);

// собирает и запускает приложение
int run();

}  // namespace

namespace {

std::unique_ptr<IPerlinNoise> make_noise(std::uint32_t seed) {
  // создаёт 2d шум перлина и упаковывает в базовый интерфейс
  return std::make_unique<PerlinNoise2D>(seed);
}

std::unique_ptr<IMapRenderer> make_renderer(std::ostream& out) {
  return std::make_unique<ConsoleRenderer>(out);
}

int run() {
  // спрашивает параметры, генерирует карту и рисует её
  ConsoleUI ui(std::cin, std::cout);
  const MapGenerationParams params = ui.read_params();

  const auto elevation_seed = static_cast<std::uint32_t>(params.moisture_seed) ^ 0x85EBCA6Bu;

  auto elevation_noise = make_noise(elevation_seed);
  auto moisture_noise = params.use_moisture
                            ? make_noise(params.moisture_seed)
                            : std::unique_ptr<IPerlinNoise>{};

  MapGenerator generator(std::move(elevation_noise),
                         std::move(moisture_noise),
                         params);

  const WorldMap map = generator.generate();

  std::unique_ptr<IMapRenderer> renderer = make_renderer(std::cout);

  ui.print_stats(map);

  return 0;
}

}  // namespace

int main() {
  // запускает приложение и переводит исключения в код возврата
  try {
    return run();
  } catch (const std::exception& ex) {
    std::cerr << "error: " << ex.what() << '\n';
    return 1;
  }
}