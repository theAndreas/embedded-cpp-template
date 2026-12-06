// Not reported by house-unused-core-include: a class the core declares and
// never defines, named only through a pointer and a cast, as a view of text in
// flash names __FlashStringHelper.

#include <Arduino.h>

namespace text {

class View {
 public:
  FlashText const* Data() const {
    return reinterpret_cast<FlashText const*>(data_);
  }

 private:
  char const* data_{nullptr};
};

}  // namespace text
