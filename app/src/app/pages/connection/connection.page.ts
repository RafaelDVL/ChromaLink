import { Component, OnInit } from '@angular/core';
import { CommonModule } from '@angular/common';
import { FormsModule } from '@angular/forms';
import { Router } from '@angular/router';
import { IonicModule } from '@ionic/angular';
import { Preferences } from '@capacitor/preferences';

import { Esp32Controller } from '../../services/esp32-controller';

const IP_STORAGE_KEY = 'esp32_host';

// The ESP32 runs as its own Access Point, so its IP is always this fixed
// default unless someone reconfigures the softAP subnet in firmware.
const DEFAULT_HOST = '192.168.4.1';

@Component({
  selector: 'app-connection',
  templateUrl: './connection.page.html',
  styleUrls: ['./connection.page.scss'],
  standalone: true,
  imports: [CommonModule, FormsModule, IonicModule],
})
export class ConnectionPage implements OnInit {
  host = DEFAULT_HOST;
  connecting = false;
  errorMessage = '';

  constructor(private controller: Esp32Controller, private router: Router) {}

  async ngOnInit(): Promise<void> {
    const { value } = await Preferences.get({ key: IP_STORAGE_KEY });
    if (value) {
      this.host = value;
    }
    this.connect();
  }

  connect(): void {
    const host = this.host.trim().replace(/^https?:\/\//, '').replace(/\/.*$/, '');
    if (!host) {
      return;
    }

    this.host = host;
    this.connecting = true;
    this.errorMessage = '';
    this.controller.setBaseUrl(host);

    this.controller.refreshState().subscribe({
      next: () => {
        this.controller.fetchEffects().subscribe({ error: () => {} });
        Preferences.set({ key: IP_STORAGE_KEY, value: host });
        this.connecting = false;
        this.router.navigateByUrl('/control');
      },
      error: () => {
        this.connecting = false;
        this.errorMessage = 'Não foi possível conectar. Verifique o IP e se o celular está na mesma rede WiFi do ESP32.';
      },
    });
  }
}
