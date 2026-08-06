import { Component, EventEmitter, Input, Output } from '@angular/core';
import { CommonModule } from '@angular/common';
import { IonicModule } from '@ionic/angular';

import { EffectInfo } from '../../models/controller-state.model';

@Component({
  selector: 'app-effect-picker',
  templateUrl: './effect-picker.component.html',
  styleUrls: ['./effect-picker.component.scss'],
  standalone: true,
  imports: [CommonModule, IonicModule],
})
export class EffectPickerComponent {
  @Input() effects: EffectInfo[] = [];
  @Input() selectedIndex: number | null = null;
  @Output() effectSelected = new EventEmitter<number>();

  select(index: number): void {
    this.effectSelected.emit(index);
  }
}
