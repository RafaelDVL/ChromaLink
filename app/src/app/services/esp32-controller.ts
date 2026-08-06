import { Injectable } from '@angular/core';
import { HttpClient } from '@angular/common/http';
import { BehaviorSubject, Observable } from 'rxjs';
import { tap } from 'rxjs/operators';

import { ControllerState, EffectInfo, RgbColor } from '../models/controller-state.model';

@Injectable({
  providedIn: 'root',
})
export class Esp32Controller {
  private baseUrl = '';

  readonly state$ = new BehaviorSubject<ControllerState | null>(null);
  readonly effects$ = new BehaviorSubject<EffectInfo[]>([]);

  constructor(private http: HttpClient) {}

  setBaseUrl(host: string): void {
    this.baseUrl = host ? `http://${this.sanitizeHost(host)}` : '';
  }

  getHost(): string {
    return this.baseUrl.replace(/^https?:\/\//, '');
  }

  refreshState(): Observable<ControllerState> {
    return this.http
      .get<ControllerState>(`${this.baseUrl}/api/state`)
      .pipe(tap((state) => this.state$.next(state)));
  }

  fetchEffects(): Observable<{ effects: EffectInfo[] }> {
    return this.http
      .get<{ effects: EffectInfo[] }>(`${this.baseUrl}/api/effects`)
      .pipe(tap((res) => this.effects$.next(res.effects)));
  }

  setEffect(index: number): Observable<EffectInfo> {
    return this.http
      .post<EffectInfo>(`${this.baseUrl}/api/effect`, { index })
      .pipe(tap((effect) => this.patchState({ effect })));
  }

  setColor(color: RgbColor): Observable<RgbColor> {
    return this.http
      .post<RgbColor>(`${this.baseUrl}/api/color`, color)
      .pipe(tap((newColor) => this.patchState({ color: newColor })));
  }

  setBrightness(brightness: number): Observable<{ brightness: number }> {
    return this.http
      .post<{ brightness: number }>(`${this.baseUrl}/api/brightness`, { brightness })
      .pipe(tap((res) => this.patchState({ brightness: res.brightness })));
  }

  setSpeed(speed: number): Observable<{ speed: number }> {
    return this.http
      .post<{ speed: number }>(`${this.baseUrl}/api/speed`, { speed })
      .pipe(tap((res) => this.patchState({ speed: res.speed })));
  }

  setDirection(reversed: boolean): Observable<{ reversed: boolean }> {
    return this.http
      .post<{ reversed: boolean }>(`${this.baseUrl}/api/direction`, { reversed })
      .pipe(tap((res) => this.patchState({ reversed: res.reversed })));
  }

  private patchState(partial: Partial<ControllerState>): void {
    const current = this.state$.value;
    if (!current) {
      return;
    }
    this.state$.next({ ...current, ...partial });
  }

  reset(): void {
    this.baseUrl = '';
    this.state$.next(null);
    this.effects$.next([]);
  }

  private sanitizeHost(host: string): string {
    return host
      .trim()
      .replace(/^https?:\/\//, '')
      .replace(/\/.*$/, '');
  }
}
