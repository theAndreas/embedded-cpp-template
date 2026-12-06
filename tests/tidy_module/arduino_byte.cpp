// The cases of house-arduino-byte. A line that the check reports ends in a
// comment `house: byte`; any other line must not be reported.
// tests/tidy_module.py runs the check on this file and compiles it as C++11.

#include <arduino.h>
#include <stdint.h>

namespace reported {

// A variable, a parameter and a return type.
byte Twice(byte value) {                              // house: byte
  byte const twice{static_cast<uint8_t>(value * 2)};  // house: byte
  return twice;
}

// A cast to it, and the global name written in full.
int Cast(int value) {
  return static_cast<byte>(value) + ::byte{1};  // house: byte
}

// A template argument, and an alias of it, where the alias is declared.
template <typename Element>
struct Box {
  Element element;
};

Box<byte> boxed{};  // house: byte

using Raw = byte;  // house: byte

// In a template, reported once where it is written, though it is instantiated
// twice.
template <typename Number>
Number Doubled(Number value) {
  byte const factor{2};  // house: byte
  return static_cast<Number>(value * factor);
}

int Instantiated() { return Doubled(1) + Doubled(2L); }

}  // namespace reported

namespace passed {

// A byte of a namespace, after the pattern of std::byte.
namespace mine {
enum class byte : unsigned char {};
}  // namespace mine

mine::byte Own(mine::byte value) { return value; }

// A name that contains the word, and the word in a comment: a byte.
uint8_t byte_count{0};

struct Frame {
  uint8_t byte;
};

// Through an alias: where the alias is declared is reported, not where it is
// used.
reported::Raw Aliased(reported::Raw value) { return value; }

// What the core declares and uses, in its own header. clang-tidy reports
// nothing in a system header anyway; the check leaves one out only to spare
// the work.
uint8_t FromTheCore() { return CoreReadsAByte(); }

}  // namespace passed
