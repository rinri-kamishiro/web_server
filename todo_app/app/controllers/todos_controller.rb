class TodosController < ApplicationController
    before_action :set_project

    def create
        @project.todos.create!(todo_params)
        redirect_to @project
    end
    
    private

    def set_project
        @project = Project.find(params[:project_id])
    end
    def todo_params
        params.require(:todo).permit(:content, :done).merge(project_id: @project_id)
    end
end