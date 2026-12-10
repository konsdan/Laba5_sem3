#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>

#include "IPerlinNoise.hpp"
#include "WorldMap.hpp"

// параметры генерации карты, передаются в MapGenerator
struct MapGenerationParams {
  std::size_t width;
  std::size_t height;
  double scale;                 // масштаб шума, больше => мельче детали
  int octaves;                  // число октав фрактального шума
  double persistence;           // амплитудный множитель октав
  double lacunarity;            // частотный множитель октав
  bool use_moisture;            // добавлять второй слой для пустыни и леса
  std::uint32_t moisture_seed;  // seed для слоя влажности
};

// генерирует карту мира на основе переданной стратегии шума
// владеет стратегией через unique_ptr, что позволяет подменять реализацию
class MapGenerator final {
  std::unique_ptr<IPerlinNoise> elevation_noise_;
  std::unique_ptr<IPerlinNoise> moisture_noise_;
  MapGenerationParams params_;

  // вычисляет координату в пространстве шума для пикселя карты
  double sample_coord(std::size_t index, std::size_t dimension) const noexcept;

  // возвращает биом по значениям высоты и влажности с учётом флага use_moisture
  Biome classify(double elevation, double moisture) const noexcept;

 public:
  // принимает стратегию высоты, опциональную стратегию влажности и параметры
  // если use_moisture выключен, moisture_noise может быть nullptr
  MapGenerator(std::unique_ptr<IPerlinNoise> elevation_noise,
               std::unique_ptr<IPerlinNoise> moisture_noise,
               MapGenerationParams params);

  // генерирует и возвращает готовую карту мира по сохранённым параметрам
  WorldMap generate() const;
};