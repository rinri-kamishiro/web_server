class CreateTodos < ActiveRecord::Migration[8.1]
  def change
    create_table :todos do |t|
      t.integer :project_id
      t.string :content
      t.boolean :done, default: false

      t.timestamps
    end
    add_foreign_key :todos, :projects, column: :project_id, primary_ky: :id
  end
end