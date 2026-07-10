class CreateProjects < ActiveRecord::Migration[8.1]
  include IdGenerateModule

  validates :title, presence: true
  
  
  def change
    create_table :projects do |t|
      t.string :title
      t.string :repeat_interval

      t.timestamps
    end
  end
end
