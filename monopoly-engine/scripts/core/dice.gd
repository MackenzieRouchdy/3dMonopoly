extends Node
class_name Dice

var die1: int = 0
var die2: int = 0

func total() -> int:
	return die1+die2

func roll() -> int:
	var rng = RandomNumberGenerator.new()
	rng.randomize()
	
	die1 = rng.randi_range(1,6)
	die2 = rng.randi_range(1,6)
	
	return total()

func is_doubles() -> bool:
	return die1==die2
