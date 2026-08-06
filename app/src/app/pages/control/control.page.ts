import { Component, OnDestroy, OnInit } from '@angular/core';
import { CommonModule } from '@angular/common';
import { IonicModule, ToastController } from '@ionic/angular';
import { Router } from '@angular/router';
import { addIcons } from 'ionicons';
import {
  colorPaletteOutline,
  optionsOutline,
  sparklesOutline,
  sunnyOutline,
  speedometerOutline,
  arrowForwardOutline,
  arrowBackOutline,
} from 'ionicons/icons';
import { Observable, Subscription } from 'rxjs';
import { debounceTime } from 'rxjs/operators';

import { Esp32Controller } from '../../services/esp32-controller';
import { ConnectionErrorService } from '../../services/connection-error.service';
import { ControllerState, EffectInfo, RgbColor } from '../../models/controller-state.model';
import { EffectPickerComponent } from '../../components/effect-picker/effect-picker.component';
import { ColorPickerComponent } from '../../components/color-picker/color-picker.component';
import { ParamSliderComponent } from '../../components/param-slider/param-slider.component';
import { LedPreviewComponent } from '../../components/led-preview/led-preview.component';

addIcons({
  'color-palette-outline': colorPaletteOutline,
  'options-outline': optionsOutline,
  'sparkles-outline': sparklesOutline,
  'sunny-outline': sunnyOutline,
  'speedometer-outline': speedometerOutline,
  'arrow-forward-outline': arrowForwardOutline,
  'arrow-back-outline': arrowBackOutline,
});

@Component({
  selector: 'app-control',
  templateUrl: './control.page.html',
  styleUrls: ['./control.page.scss'],
  standalone: true,
  imports: [
    CommonModule,
    IonicModule,
    EffectPickerComponent,
    ColorPickerComponent,
    ParamSliderComponent,
    LedPreviewComponent,
  ],
})
export class ControlPage implements OnInit, OnDestroy {
  state$: Observable<ControllerState | null>;
  effects$: Observable<EffectInfo[]>;

  private connectionErrorsSub: Subscription | null = null;

  constructor(
    private controller: Esp32Controller,
    private connectionErrors: ConnectionErrorService,
    private router: Router,
    private toast: ToastController
  ) {
    this.state$ = this.controller.state$.asObservable();
    this.effects$ = this.controller.effects$.asObservable();
  }

  ngOnInit(): void {
    this.controller.refreshState().subscribe({ error: () => {} });
    this.controller.fetchEffects().subscribe({ error: () => {} });

    // Debounced so a burst of failed requests (e.g. while the WiFi is
    // reconnecting) only triggers one trip back to the connection screen.
    this.connectionErrorsSub = this.connectionErrors.errors$
      .pipe(debounceTime(500))
      .subscribe(() => {
        this.handleConnectionLost();
      });
  }

  ngOnDestroy(): void {
    this.connectionErrorsSub?.unsubscribe();
  }

  private async handleConnectionLost(): Promise<void> {
    this.controller.reset();
    const toast = await this.toast.create({
      message: 'Conexão com o ESP32 perdida. Verifique o WiFi e reconecte.',
      duration: 3000,
      color: 'danger',
    });
    await toast.present();
    this.router.navigateByUrl('/connection');
  }

  onEffectSelected(index: number): void {
    this.controller.setEffect(index).subscribe({ error: () => {} });
  }

  onColorChanged(color: RgbColor): void {
    this.controller.setColor(color).subscribe({ error: () => {} });
  }

  onBrightnessChanged(value: number): void {
    this.controller.setBrightness(value).subscribe({ error: () => {} });
  }

  onSpeedChanged(value: number): void {
    this.controller.setSpeed(value).subscribe({ error: () => {} });
  }

  onDirectionSegmentChange(event: CustomEvent): void {
    const reversed = (event.detail as { value: string }).value === 'reverse';
    this.controller.setDirection(reversed).subscribe({ error: () => {} });
  }
}
