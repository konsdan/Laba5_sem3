#include "WorldMap.hpp"

#include <stdexcept>

namespace {

// вычисляет плоский индекс по двумерным координатам
std::size_t flat_index(std::size_t x, std::size_t y, std::size_t width) noexcept;

}  // namespace

namespace {

std::size_t flat_index(std::size_t x, std::size_t y, std::size_t width) noexcept {
  // переводит (x, y) в индекс одномерного вектора
  return y * width + x;
}

}  // namespace

WorldMap::WorldMap(std::size_t width, std::size_t height)
    : width_(width), height_(height), cells_() {
  // создаёт карту заданного размера
  // бросает invalid_argument если размер нулевой
  if (width_ == 0 || height_ == 0) {
    throw std::invalid_argument("WorldMap: width and height must be > 0");
  }
  cells_.assign(width_ * height_, MapCell{Biome::Ocean, -1.0});
}

MapCell& WorldMap::at(std::size_t x, std::size_t y) noexcept {
  // даёт изменяемый доступ к ячейке без проверки границ
  return cells_[flat_index(x, y, width_)];
}

const MapCell& WorldMap::at(std::size_t x, std::size_t y) const noexcept {
  // даёт константный доступ к ячейке без проверки границ
  return cells_[flat_index(x, y, width_)];
}

std::size_t WorldMap::width() const noexcept {
  // возвращает ширину карты
  return width_;
}

std::size_t WorldMap::height() const noexcept {
  // возвращает высоту карты
  return height_;
}

std::size_t WorldMap::size() const noexcept {
  // возвращает общее число ячеек
  return cells_.size();
}