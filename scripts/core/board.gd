# board.gd
extends Node
class_name Board

var spaces: Array[Space] = []

func get_space(index: int) -> Space:
	return spaces[index% Constants.TOTAL_SPACES]

func get_spaces_by_group(color: String) -> Array[Space]:
	var group=[]
	for s in spaces:
		if s.color_group == color:
			group.append(s)
	return group
