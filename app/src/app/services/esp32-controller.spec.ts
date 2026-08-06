import { TestBed } from '@angular/core/testing';

import { Esp32Controller } from './esp32-controller';

describe('Esp32Controller', () => {
  let service: Esp32Controller;

  beforeEach(() => {
    TestBed.configureTestingModule({});
    service = TestBed.inject(Esp32Controller);
  });

  it('should be created', () => {
    expect(service).toBeTruthy();
  });
});
