#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "Biome.hpp"

// ячейка карты: биом и высота для отладки и отрисовки
struct MapCell {
  Biome biome;
  double elevation;
};

// двумерная карта мира, владеет сеткой ячеек через raii
// инвариант: ширина и высота больше нуля, размер вектора = width * height
class WorldMap final {
  std::size_t width_;
  std::size_t height_;
  std::vector<MapCell> cells_;

 public:
  // создаёт карту заданного размера, заполненную биомом ocean
  // width и height должны быть больше нуля
  WorldMap(std::size_t width, std::size_t height);

  // доступ к ячейке по координатам, без проверки границ для скорости
  // используется генератором после валидации параметров
  MapCell& at(std::size_t x, std::size_t y) noexcept;
  const MapCell& at(std::size_t x, std::size_t y) const noexcept;

  // ширина карты в ячейках
  std::size_t width() const noexcept;

  // высота карты в ячейках
  std::size_t height() const noexcept;

  // общее число ячеек
  std::size_t size() const noexcept;
};