# frozen_string_literal: true
require "json"
require_relative "shape"

module Shapes
  LIMIT = 10
  Point = Struct.new(:x, :y)

  # A box that holds things.
  class Box < Shape
    include Comparable
    attr_reader :name, :items

    def initialize(name, items: [], **rest)
      @name = name
      @items = items
      @@made ||= 0
      super(rest)
    end

    def self.empty = new("none")

    def each(&block)
      return to_enum(:each) unless block_given?
      items.each_with_index do |item, i|
        puts "#{i}: #{item.name.upcase}" if item && i < LIMIT
      end
    end

    def <=>(other)
      case other
      when Box then items.size <=> other.items.size
      else 0
      end
    rescue ArgumentError, TypeError => e
      warn %(bad: #{e.message})
    ensure
      @seen = true
    end
  end
end

case { size: 3 }
in { size: Integer => n } if n > 2 then puts n
end
sql = <<~SQL
  select * from boxes where name = '#{ARGV.first}'
SQL
words = %w[one two three].map(&:to_sym).select { |w| w =~ /^t\w+/i }
hash = { "a" => 1, b: 2.5, c: nil, d: -> (x) { x * 2 } }
puts sql, words.inspect, hash.dig(:d)&.call(4)
