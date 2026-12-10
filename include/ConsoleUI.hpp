#pragma once

#include <cstdint>
#include <istream>
#include <ostream>

#include "MapGenerator.hpp"

// консольный ui слой: спрашивает у пользователя параметры генерации
// и печатает итоговую статистику по сгенерированной карте
class ConsoleUI final {
  std::istream& in_;
  std::ostream& out_;

  // читает целое число с проверкой диапазона и повтором при ошибке
  long read_long(const char* prompt, long min_value, long max_value) const;

  // читает вещественное число с проверкой диапазона и повтором при ошибке
  double read_double(const char* prompt, double min_value, double max_value) const;

  // читает беззнаковое 32-битное число для seed
  std::uint32_t read_seed(const char* prompt) const;

 public:
  // временем жизни управляет вызывающая сторона
  ConsoleUI(std::istream& in, std::ostream& out);

  // запрашивает у пользователя размеры карты, seed и параметры шума
  // возвращает готовую структуру параметров генерации
  MapGenerationParams read_params() const;

  // печатает статистику по карте: размер и количество ячеек каждого биома
  void print_stats(const WorldMap& map) const;
};