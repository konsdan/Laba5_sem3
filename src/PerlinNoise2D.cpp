#include "PerlinNoise2D.hpp"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <random>

namespace {

/// Размер базовой таблицы перестановок (классическое значение Перлина)
constexpr std::size_t kPermSize = 256;
/// Полная таблица перестановок — удвоенная, чтобы избежать операции % при индексации
constexpr std::size_t kPermTableSize = kPermSize * 2;

}  // namespace

PerlinNoise2D::PerlinNoise2D(std::uint32_t seed)
    : seed_(seed) {
  // Создаём последовательность 0..255
  std::vector<std::uint8_t> base(kPermSize);
  std::iota(base.begin(), base.end(), static_cast<std::uint8_t>(0));

  // 2. Перемешиваем её детерминированным ГПСЧ, инициализированным seed
  std::mt19937 rng(seed_);
  std::shuffle(base.begin(), base.end(), rng);

  // 3. Дублируем, чтобы индексировать без переполнения
  permutation_.resize(kPermTableSize);
  for (std::size_t i = 0; i < kPermTableSize; ++i) {
    permutation_[i] = base[i % kPermSize];
  }
}

double PerlinNoise2D::fade(double t) noexcept {
  // Улучшенная кривая Перлина: устраняет разрывы второй производной
  return t * t * t * (t * (t * 6.0 - 15.0) + 10.0);
}

double PerlinNoise2D::lerp(double a, double b, double t) noexcept {
  return a + t * (b - a);
}

double PerlinNoise2D::grad(std::uint8_t hash, double x, double y) noexcept {
  // Берём младшие 4 бита хэша => 16 вариантов, но используем 8
  // градиентов (по сторонам и диагоналям единичного квадрата)
  switch (hash & 0x07) {
    case 0:
      return x + y;
    case 1:
      return x - y;
    case 2:
      return -x + y;
    case 3:
      return -x - y;
    case 4:
      return x;
    case 5:
      return -x;
    case 6:
      return y;
    case 7:
      return -y;
    default:
      return 0.0;  // недостижимо
  }
}

double PerlinNoise2D::noise(double x, double y) const {
  // Определяем целочисленные углы решётки
  const double xf = std::floor(x);
  const double yf = std::floor(y);

  // Приводим к положительному диапазону, чтобы индексация была корректной
  const int xi = static_cast<int>(static_cast<long long>(xf) & 0xFF);
  const int yi = static_cast<int>(static_cast<long long>(yf) & 0xFF);

  // Локальные координаты внутри клетки [0, 1)
  const double xf_local = x - xf;
  const double yf_local = y - yf;

  // Сглаженные параметры интерполяции
  const double u = fade(xf_local);
  const double v = fade(yf_local);

  // Хэши четырёх углов клетки
  const std::uint8_t aa = permutation_[permutation_[xi] + yi];
  const std::uint8_t ab = permutation_[permutation_[xi] + yi + 1];
  const std::uint8_t ba = permutation_[permutation_[xi + 1] + yi];
  const std::uint8_t bb = permutation_[permutation_[xi + 1] + yi + 1];

  // Скалярные произведения градиентов и векторов до углов
  const double x1 = lerp(grad(aa, xf_local, yf_local),
                         grad(ba, xf_local - 1.0, yf_local), u);
  const double x2 = lerp(grad(ab, xf_local, yf_local - 1.0),
                         grad(bb, xf_local - 1.0, yf_local - 1.0), u);

  // Финальная интерполяция по Y
  // Классический Перлин даёт значения примерно в [-1, 1]; нормируем
  // умножением на sqrt(2), т.к. диагональные градиенты дают до ±sqrt(2).
  const double value = lerp(x1, x2, v);
  return std::clamp(value, -1.0, 1.0);
}

// Фрактальный шум (сумма октав)
double PerlinNoise2D::fractal(double x,
                              double y,
                              int octaves,
                              double persistence,
                              double lacunarity) const {
  if (octaves < 1) octaves = 1;

  double total = 0.0;
  double amplitude = 1.0;
  double frequency = 1.0;
  double maxValue = 0.0;  // для нормировки в [-1, 1]

  for (int i = 0; i < octaves; ++i) {
    total += noise(x * frequency, y * frequency) * amplitude;
    maxValue += amplitude;

    amplitude *= persistence;
    frequency *= lacunarity;
  }

  if (maxValue <= 0.0) return 0.0;
  return std::clamp(total / maxValue, -1.0, 1.0);
}