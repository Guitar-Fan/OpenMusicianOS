#include "uart.hpp"

#include <cstdint>

#include "drivers/audio.hpp"
#include "drivers/keyboard.hpp"
#include "drivers/mouse.hpp"
#include "drivers/timer.hpp"
#include "music/sequencer.hpp"

extern "C" void kernel_main() {
  kernel::uart_puts("OpenMusicianOS ARM booted.\n");
  kernel::uart_puts("Hello World from AArch64 kernel.\n");

  kernel::drivers::timer::init();
  kernel::drivers::keyboard::init();
  kernel::drivers::mouse::init(320, 240);
  kernel::drivers::audio::init(48000);
  kernel::drivers::audio::set_master_gain_q15(24000);
  kernel::drivers::audio::set_cycle_budget(180000);
  kernel::music::init(48000);

  kernel::uart_puts("Drivers initialized: timer, keyboard, mouse, audio.\n");
  kernel::uart_puts("Music runtime: fixed-point synth + adaptive polyphony enabled.\n");

  std::int16_t block[128] = {};
  std::uint64_t loops = 0;

  while (true) {
    kernel::music::render_block(block, 128);
    ++loops;

    if ((loops % 256u) == 0u) {
      kernel::uart_puts("music step=");
      kernel::uart_put_u64(kernel::music::current_step());
      kernel::uart_puts(" active_voices=");
      kernel::uart_put_u64(kernel::drivers::audio::active_voices());
      kernel::uart_puts(" voice_limit=");
      kernel::uart_put_u64(kernel::drivers::audio::dynamic_voice_limit());
      kernel::uart_puts(" cycles_last_block=");
      kernel::uart_put_u64(kernel::drivers::audio::cpu_cycles_last_block());
      kernel::uart_puts("\n");
    }
  }
}
