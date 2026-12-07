
#pragma once

enum class LedColor {
  Off,
  Red,
  Green,
  Blue,
  Yellow,
  Cyan,
  Magenta,
  White
};

struct RgbChannels {
  bool red;
  bool green;
  bool blue;
};

inline RgbChannels getRgbChannels(LedColor color) {

  switch (color) {

    case LedColor::Red:
      return {true, false, false};

    case LedColor::Green:
      return {false, true, false};

    case LedColor::Blue:
      return {false, false, true};

    case LedColor::Yellow:
      return {true, true, false};

    case LedColor::Cyan:
      return {false, true, true};

    case LedColor::Magenta:
      return {true, false, true};

    case LedColor::White:
      return {true, true, true};

    case LedColor::Off:
    default:
      return {false, false, false};
  }
}
