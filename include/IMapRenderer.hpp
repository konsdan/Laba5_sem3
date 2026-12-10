#pragma once

#include "WorldMap.hpp"

// абстрактный интерфейс отрисовки карты
// позволяет подменять консольный вывод на графический без изменения остального кода
class IMapRenderer {
 public:
  virtual ~IMapRenderer() = default;

  // отрисовывает карту в выбранном бэкенде
  virtual void render(const WorldMap& map) const = 0;
};