class_name Constants
enum SquareType {
	GO,
	PROPERTY,
	STATION,
	UTILITY,
	CHANCE,
	COMMUNITY_CHEST,
	TAX,
	JAIL,
	GO_TO_JAIL,
	FREE_PARKING
}

enum PlayerAction {
	ROLL_DICE,
	BUY_PROPERTY,
	PAY_RENT,
	DRAW_CARD,
	END_TURN,
	MORTGAGE
}

const STARTING_MONEY: int = 1500
const GO_BONUS: int = 200
const BOARD_SIZE: int = 40
const MAX_PLAYERS: int = 8
const MAX_HOUSES: int = 32
const MAX_HOTELS: int = 12
const TOTAL_SPACES: int = 40
const TAX_PRICE: int = 200
const PRISON_ESCAPE_PRICE: int = 50
