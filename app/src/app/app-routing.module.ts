import { NgModule } from '@angular/core';
import { PreloadAllModules, RouterModule, Routes } from '@angular/router';

const routes: Routes = [
  {
    path: '',
    redirectTo: 'connection',
    pathMatch: 'full'
  },
  {
    path: 'connection',
    loadComponent: () => import('./pages/connection/connection.page').then( m => m.ConnectionPage)
  },
  {
    path: 'control',
    loadComponent: () => import('./pages/control/control.page').then( m => m.ControlPage)
  },
];

@NgModule({
  imports: [
    RouterModule.forRoot(routes, { preloadingStrategy: PreloadAllModules })
  ],
  exports: [RouterModule]
})
export class AppRoutingModule { }
