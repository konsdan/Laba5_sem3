#pragma once

#include <cstdint>
#include <memory>
#include <vector>

#include "IPerlinNoise.hpp"

// Реализация 2D-шума Перлина
// Использует таблицу перестановок (permutation table) размера 512,
// заполняемую детерминированным образом по заданному seed.
// Это обеспечивает воспроизводимость карты при одинаковом seed.

class PerlinNoise2D final : public IPerlinNoise {
  std::uint32_t seed_;
  std::vector<std::uint8_t> permutation_;  // 512 элементов

  // Плавная интерполяционная кривая Перлина: 6t^5 - 15t^4 + 10t^3
  static double fade(double t) noexcept;

  // Линейная интерполяция: a + t*(b - a)
  static double lerp(double a, double b, double t) noexcept;

  /// Скалярное произведение вектора-градиента и вектора (x, y).
  /// hash задаёт выбор одного из 8 градиентов.
  static double grad(std::uint8_t hash, double x, double y) noexcept;

 public:
  // начальное значение генератора перестановок.
  // Одинаковый seed => одинаковая карта шума.
  explicit PerlinNoise2D(std::uint32_t seed = 0);

  PerlinNoise2D(const PerlinNoise2D&) = delete;
  PerlinNoise2D& operator=(const PerlinNoise2D&) = delete;

  PerlinNoise2D(PerlinNoise2D&&) noexcept = default;
  PerlinNoise2D& operator=(PerlinNoise2D&&) noexcept = default;

  ~PerlinNoise2D() override = default;

  double noise(double x, double y) const override;

  double fractal(double x,
                 double y,
                 int octaves = 4,
                 double persistence = 0.5,
                 double lacunarity = 2.0) const override;

  [[nodiscard]] std::uint32_t seed() const noexcept { return seed_; }
};