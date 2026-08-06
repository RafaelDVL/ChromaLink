import { Component, EventEmitter, Input, OnDestroy, Output } from '@angular/core';
import { IonicModule } from '@ionic/angular';
import { Subject } from 'rxjs';
import { debounceTime } from 'rxjs/operators';

import { RgbColor } from '../../models/controller-state.model';

@Component({
  selector: 'app-color-picker',
  templateUrl: './color-picker.component.html',
  styleUrls: ['./color-picker.component.scss'],
  standalone: true,
  imports: [IonicModule],
})
export class ColorPickerComponent implements OnDestroy {
  @Input() color: RgbColor = { r: 255, g: 255, b: 255 };
  @Output() colorChanged = new EventEmitter<RgbColor>();

  // Debounced so rapid typing on the RGB inputs doesn't flood the ESP32
  // with one request per keystroke.
  private readonly change$ = new Subject<RgbColor>();
  private readonly subscription = this.change$
    .pipe(debounceTime(150))
    .subscribe((color) => this.colorChanged.emit(color));

  get hex(): string {
    const toHex = (n: number) => n.toString(16).padStart(2, '0');
    return `#${toHex(this.color.r)}${toHex(this.color.g)}${toHex(this.color.b)}`;
  }

  onInput(event: Event): void {
    const hex = (event.target as HTMLInputElement).value;
    const r = parseInt(hex.slice(1, 3), 16);
    const g = parseInt(hex.slice(3, 5), 16);
    const b = parseInt(hex.slice(5, 7), 16);
    this.change$.next({ r, g, b });
  }

  onChannelChange(channel: 'r' | 'g' | 'b', event: CustomEvent): void {
    const raw = Number((event.detail as { value: string }).value);
    const clamped = Number.isFinite(raw) ? Math.min(255, Math.max(0, Math.round(raw))) : 0;
    this.change$.next({ ...this.color, [channel]: clamped });
  }

  ngOnDestroy(): void {
    this.subscription.unsubscribe();
  }
}
