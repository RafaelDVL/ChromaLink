import { Component, Input, OnChanges, OnDestroy, SimpleChanges } from '@angular/core';
import { CommonModule } from '@angular/common';

import { RgbColor } from '../../models/controller-state.model';

const LED_COUNT = 20;
const TICK_MS = 100;
const FIRE_PALETTE = ['#200000', '#661a00', '#b33d00', '#ff6a00', '#ffb347'];

// Illustrative, not a pixel-accurate mirror of the firmware's FastLED math —
// just enough per effect to give a visual sense of what it looks like.
@Component({
  selector: 'app-led-preview',
  templateUrl: './led-preview.component.html',
  styleUrls: ['./led-preview.component.scss'],
  standalone: true,
  imports: [CommonModule],
})
export class LedPreviewComponent implements OnChanges, OnDestroy {
  @Input() effectName = '';
  @Input() color: RgbColor = { r: 255, g: 255, b: 255 };
  @Input() reversed = false;

  leds: string[] = new Array(LED_COUNT).fill('#000000');

  private tick = 0;
  private timer: ReturnType<typeof setInterval> | null = null;

  ngOnChanges(changes: SimpleChanges): void {
    if (changes['effectName']) {
      this.tick = 0;
      this.restart();
    }
  }

  ngOnDestroy(): void {
    this.stop();
  }

  private restart(): void {
    this.stop();
    this.render();
    this.timer = setInterval(() => {
      this.tick++;
      this.render();
    }, TICK_MS);
  }

  private stop(): void {
    if (this.timer !== null) {
      clearInterval(this.timer);
      this.timer = null;
    }
  }

  private render(): void {
    const { r, g, b } = this.color;
    const base = `rgb(${r}, ${g}, ${b})`;
    const dir = this.reversed ? -1 : 1;

    switch (this.effectName) {
      case 'solid':
        this.leds = new Array(LED_COUNT).fill(base);
        break;

      case 'rainbow': {
        const hue = this.normalizeHue(this.tick * 6 * dir);
        this.leds = new Array(LED_COUNT).fill(`hsl(${hue}, 100%, 50%)`);
        break;
      }

      case 'rainbow_cycle':
        this.leds = Array.from({ length: LED_COUNT }, (_, i) => {
          const hue = this.normalizeHue(i * (360 / LED_COUNT) + this.tick * 4 * dir);
          return `hsl(${hue}, 100%, 50%)`;
        });
        break;

      case 'comet': {
        const step = this.tick % LED_COUNT;
        const pos = this.reversed ? LED_COUNT - 1 - step : step;
        this.leds = Array.from({ length: LED_COUNT }, (_, i) =>
          i === pos ? base : `rgba(${r}, ${g}, ${b}, 0.15)`
        );
        break;
      }

      case 'breathing': {
        const level = (Math.sin(this.tick / 4) + 1) / 2;
        const alpha = (0.15 + level * 0.85).toFixed(2);
        this.leds = new Array(LED_COUNT).fill(`rgba(${r}, ${g}, ${b}, ${alpha})`);
        break;
      }

      case 'fire':
        this.leds = Array.from(
          { length: LED_COUNT },
          () => FIRE_PALETTE[Math.floor(Math.random() * FIRE_PALETTE.length)]
        );
        break;

      case 'sparkle':
        this.leds = Array.from({ length: LED_COUNT }, () => (Math.random() < 0.15 ? base : '#000000'));
        break;

      case 'color_wipe': {
        const cycle = LED_COUNT * 2;
        const step = this.tick % cycle;
        this.leds = Array.from({ length: LED_COUNT }, (_, i) => {
          const idx = this.reversed ? LED_COUNT - 1 - i : i;
          if (step < LED_COUNT) {
            return idx < step ? base : '#000000';
          }
          const erased = step - LED_COUNT;
          return idx < erased ? '#000000' : base;
        });
        break;
      }

      case 'strobe':
        this.leds = new Array(LED_COUNT).fill(this.tick % 4 < 2 ? base : '#000000');
        break;

      default:
        this.leds = new Array(LED_COUNT).fill('#000000');
    }
  }

  private normalizeHue(hue: number): number {
    const wrapped = hue % 360;
    return wrapped < 0 ? wrapped + 360 : wrapped;
  }
}
