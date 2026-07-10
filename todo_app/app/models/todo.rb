class Todo < ApplicationRecord
    belongs-to :project

    validates :done, presence :true
    attribute :done, :boolean, default: false
end
