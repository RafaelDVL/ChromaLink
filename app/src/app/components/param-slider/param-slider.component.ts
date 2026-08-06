import { Component, EventEmitter, Input, OnDestroy, Output } from '@angular/core';
import { CommonModule } from '@angular/common';
import { IonicModule } from '@ionic/angular';
import { Subject } from 'rxjs';
import { debounceTime } from 'rxjs/operators';

@Component({
  selector: 'app-param-slider',
  templateUrl: './param-slider.component.html',
  styleUrls: ['./param-slider.component.scss'],
  standalone: true,
  imports: [CommonModule, IonicModule],
})
export class ParamSliderComponent implements OnDestroy {
  @Input() label = '';
  @Input() icon = '';
  @Input() min = 0;
  @Input() max = 255;
  @Input() value = 0;
  @Output() valueChanged = new EventEmitter<number>();

  // Debounced so dragging the slider doesn't flood the ESP32 with a
  // request per pixel of movement.
  private readonly change$ = new Subject<number>();
  private readonly subscription = this.change$
    .pipe(debounceTime(150))
    .subscribe((v) => this.valueChanged.emit(v));

  onIonInput(event: CustomEvent): void {
    const v = (event.detail as { value: number }).value;
    this.value = v;
    this.change$.next(v);
  }

  ngOnDestroy(): void {
    this.subscription.unsubscribe();
  }
}
