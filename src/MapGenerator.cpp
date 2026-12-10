#include "MapGenerator.hpp"

#include <stdexcept>
#include <utility>

namespace {

// проверяет корректность параметров генерации
void validate_params(const MapGenerationParams& params);

}  // namespace

namespace {

void validate_params(const MapGenerationParams& params) {
  // проверяет, что параметры генерации осмысленны
  // бросает invalid_argument при нарушении инвариантов
  if (params.width == 0 || params.height == 0) {
    throw std::invalid_argument("MapGenerator: width and height must be > 0");
  }
  if (params.scale <= 0.0) {
    throw std::invalid_argument("MapGenerator: scale must be > 0");
  }
  if (params.octaves < 1) {
    throw std::invalid_argument("MapGenerator: octaves must be >= 1");
  }
  if (params.persistence <= 0.0 || params.persistence > 1.0) {
    throw std::invalid_argument("MapGenerator: persistence must be in (0, 1]");
  }
  if (params.lacunarity < 1.0) {
    throw std::invalid_argument("MapGenerator: lacunarity must be >= 1");
  }
}

}  // namespace

MapGenerator::MapGenerator(std::unique_ptr<IPerlinNoise> elevation_noise,
                           std::unique_ptr<IPerlinNoise> moisture_noise,
                           MapGenerationParams params)
    : elevation_noise_(std::move(elevation_noise)), moisture_noise_(std::move(moisture_noise)), params_(params) {
  // создаёт генератор, забирая стратегии шума во владение
  // бросает invalid_argument при некорректных параметрах или пустой стратегии высоты
  validate_params(params_);
  if (!elevation_noise_) {
    throw std::invalid_argument("MapGenerator: elevation_noise must not be null");
  }
  if (params_.use_moisture && !moisture_noise_) {
    throw std::invalid_argument("MapGenerator: moisture_noise required when use_moisture is set");
  }
}

WorldMap MapGenerator::generate() const {
  // генерирует карту: для каждого пикселя считает высоту и влажность,
  // определяет биом и записывает в ячейку
  WorldMap map(params_.width, params_.height);

  for (std::size_t y = 0; y < params_.height; ++y) {
    for (std::size_t x = 0; x < params_.width; ++x) {
      const double nx = sample_coord(x, params_.width);
      const double ny = sample_coord(y, params_.height);

      const double elevation = elevation_noise_->fractal(
          nx, ny, params_.octaves, params_.persistence, params_.lacunarity);

      double moisture = 0.0;
      if (params_.use_moisture) {
        moisture = moisture_noise_->fractal(
            nx, ny, params_.octaves, params_.persistence, params_.lacunarity);
      }

      MapCell& cell = map.at(x, y);
      cell.elevation = elevation;
      cell.biome = classify(elevation, moisture);
    }
  }

  return map;
}

double MapGenerator::sample_coord(std::size_t index, std::size_t dimension) const noexcept {
  // переводит индекс пикселя в координату шума с учётом масштаба
  // деление на dimension делает карту независимой от размера окна
  const double norm = static_cast<double>(index) / static_cast<double>(dimension);
  return norm * params_.scale;
}

Biome MapGenerator::classify(double elevation, double moisture) const noexcept {
  // выбирает биом по высоте и влажности с учётом флага use_moisture
  if (params_.use_moisture) {
    return BiomeUtils::from_elevation_and_moisture(elevation, moisture);
  }
  return BiomeUtils::from_elevation(elevation);
}