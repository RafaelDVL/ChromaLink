import { Injectable } from '@angular/core';
import { HttpErrorResponse } from '@angular/common/http';
import { Subject } from 'rxjs';

// A central place for the app to learn about network failures reaching the
// ESP32 (e.g. the phone left the WiFi, or the controller rebooted). The HTTP
// interceptor forwards HttpErrorResponse with status 0 (network unreachable)
// here, and pages subscribe to react (toast + back to the connection screen).
@Injectable({
  providedIn: 'root',
})
export class ConnectionErrorService {
  private readonly source = new Subject<HttpErrorResponse>();

  readonly errors$ = this.source.asObservable();

  notify(error: HttpErrorResponse): void {
    this.source.next(error);
  }
}