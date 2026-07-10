Rails.application.routes.draw do
  resources :todos
  resources :projects
  devise_for :users
  root "home#index"

  get "/todo_app", to:"home#index"
  get "/todo_app/project", to:"projects#index"

end
