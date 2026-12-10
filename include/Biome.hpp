#pragma once

#include <cstdint>
#include <string_view>

// тип ландшафта, получаемый из значения шума перлина
enum class Biome : std::uint8_t {
  Ocean = 0,  // глубокое море
  Sea,        // мелкое море
  Beach,      // пляж / побережье
  Desert,     // пустыня
  Plains,     // равнины
  Forest,     // лес
  Hills,      // холмы
  Mountains,  // горы
  Snow,       // снежные вершины
  Count       // количество биомов, служебное значение
};

// утилиты для работы с биомом: символ для консоли, название, признак воды
class BiomeUtils final {
 public:
  // возвращает ascii символ для отрисовки биома в консоли
  static char symbol(Biome biome) noexcept;

  // возвращает человекочитаемое имя биома
  static std::string_view name(Biome biome) noexcept;

  // проверяет, является ли биом водным
  static bool is_water(Biome biome) noexcept;

  // преобразует значение шума [-1, 1] в биом по порогам
  // влажность опциональна и используется для разделения пустыни и леса
  static Biome from_elevation(double elevation) noexcept;

  // расширенный вариант: высота и влажность
  static Biome from_elevation_and_moisture(double elevation,
                                           double moisture) noexcept;
};