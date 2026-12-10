#pragma once

#include <cstddef>

// Абстрактный интерфейс генератора шума Перлина
// Все реализации должны возвращать значения, нормированные в диапазон [-1.0, 1.0]
// Это позволяет комбинировать разные реализации и использовать их в качестве стратегий при генерации карты
class IPerlinNoise {
 public:
  virtual ~IPerlinNoise() = default;

  // Возвращает значение шума в точке (x, y)
  // Значение в диапазоне [-1.0, 1.0]
  virtual double noise(double x, double y) const = 0;

  // Фрактальный (многооктавный) шум - сумма октав базового шума.
  // Возвращает значение в диапазоне [-1.0, 1.0]
  virtual double fractal(double x,
                         double y,
                         int octaves = 4,
                         double persistence = 0.5,
                         double lacunarity = 2.0) const = 0;
};