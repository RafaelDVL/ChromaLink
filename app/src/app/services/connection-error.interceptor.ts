import { Injectable } from '@angular/core';
import {
  HttpErrorResponse,
  HttpEvent,
  HttpHandler,
  HttpInterceptor,
  HttpRequest,
} from '@angular/common/http';
import { Observable, throwError } from 'rxjs';
import { catchError } from 'rxjs/operators';

import { ConnectionErrorService } from './connection-error.service';

@Injectable()
export class ConnectionErrorInterceptor implements HttpInterceptor {
  constructor(private connectionErrors: ConnectionErrorService) {}

  intercept(req: HttpRequest<unknown>, next: HttpHandler): Observable<HttpEvent<unknown>> {
    return next.handle(req).pipe(
      catchError((error: HttpErrorResponse) => {
        // status 0 means the request never got a response (network down / host unreachable).
        if (error.status === 0) {
          this.connectionErrors.notify(error);
        }
        return throwError(() => error);
      })
    );
  }
}