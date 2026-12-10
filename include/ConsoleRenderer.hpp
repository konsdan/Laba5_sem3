#pragma once

#include <ostream>

#include "IMapRenderer.hpp"

// рисует карту ascii символами биомов
class ConsoleRenderer final : public IMapRenderer {
  std::ostream& out_;

  // печатает легенду: символ, имя биома и признак воды
  void print_legend() const;

 public:
  // принимает поток вывода, время жизни потока контролирует вызывающая сторона
  explicit ConsoleRenderer(std::ostream& out);

  // печатает карту посимвольно и легенду биомов
  void render(const WorldMap& map) const override;
};