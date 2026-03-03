BEGIN;

-- =========================================================
-- reset
-- =========================================================
DROP TABLE IF EXISTS result CASCADE;
DROP TABLE IF EXISTS game_save CASCADE;
DROP TABLE IF EXISTS game_player CASCADE;
DROP TABLE IF EXISTS game CASCADE;
DROP TABLE IF EXISTS app_user CASCADE;
DROP TABLE IF EXISTS skin CASCADE;

-- =========================================================
-- 1) SKIN
-- =========================================================
CREATE TABLE skin (
    id SERIAL PRIMARY KEY,
    code VARCHAR(20) NOT NULL UNIQUE,
    skin_type VARCHAR(20) NOT NULL,
    name VARCHAR(50) NOT NULL,

    CONSTRAINT skin_type_chk
        CHECK (skin_type IN ('PIECE', 'BOARD'))
);

-- =========================================================
-- 2) USER
-- =========================================================
CREATE TABLE app_user (
    id SERIAL PRIMARY KEY,
    user_name VARCHAR(50) NOT NULL UNIQUE,
    password_hash VARCHAR(255) NOT NULL,
    created_at TIMESTAMP NOT NULL DEFAULT NOW(),
    last_login TIMESTAMP
);

-- =========================================================
-- 3) GAME
-- =========================================================
CREATE TABLE game (
    id SERIAL PRIMARY KEY,
    code VARCHAR(10) NOT NULL UNIQUE,
    status VARCHAR(20) NOT NULL,
    created_at TIMESTAMP NOT NULL DEFAULT NOW(),
    ended_at TIMESTAMP,

    creator_id INT NOT NULL,
    board_skin_id INT NOT NULL,

    CONSTRAINT game_status_chk
        CHECK (status IN ('LOBBY', 'IN_GAME', 'FINISHED')),

    CONSTRAINT game_creator_fk
        FOREIGN KEY (creator_id)
        REFERENCES app_user(id)
        ON DELETE RESTRICT,

    CONSTRAINT game_board_skin_fk
        FOREIGN KEY (board_skin_id)
        REFERENCES skin(id)
        ON DELETE RESTRICT
);

-- =========================================================
-- 4) GAME_PLAYER 
-- =========================================================
CREATE TABLE game_player (
    game_id INT NOT NULL,
    user_id INT NOT NULL,

    player_order INT NOT NULL,
    is_host BOOLEAN NOT NULL DEFAULT FALSE,
    is_ready BOOLEAN NOT NULL DEFAULT FALSE,
    joined_at TIMESTAMP NOT NULL DEFAULT NOW(),

    piece_skin_id INT NOT NULL,

    PRIMARY KEY (game_id, user_id),

    CONSTRAINT gp_game_fk
        FOREIGN KEY (game_id)
        REFERENCES game(id)
        ON DELETE CASCADE,

    CONSTRAINT gp_user_fk
        FOREIGN KEY (user_id)
        REFERENCES app_user(id)
        ON DELETE CASCADE,

    CONSTRAINT gp_piece_skin_fk
        FOREIGN KEY (piece_skin_id)
        REFERENCES skin(id)
        ON DELETE RESTRICT,

    CONSTRAINT gp_player_order_chk
        CHECK (player_order >= 1)
);

-- ordre de jeu unique dans une partie
CREATE UNIQUE INDEX uq_game_player_order
    ON game_player(game_id, player_order);

-- =========================================================
-- 5) GAME_SAVE (snapshots par tour)
-- =========================================================
CREATE TABLE game_save (
    id SERIAL PRIMARY KEY,
    game_id INT NOT NULL,
    turn_number INT NOT NULL,
    state_json JSONB NOT NULL,
    created_at TIMESTAMP NOT NULL DEFAULT NOW(),

    CONSTRAINT gs_game_fk
        FOREIGN KEY (game_id)
        REFERENCES game(id)
        ON DELETE CASCADE
);

-- une sauvegarde par tour et par partie
CREATE UNIQUE INDEX uq_game_save_turn
    ON game_save(game_id, turn_number);

-- =========================================================
-- 6) RESULT 
-- =========================================================
CREATE TABLE result (
    id SERIAL PRIMARY KEY,
    game_id INT NOT NULL,
    user_id INT NOT NULL,

    rank INT,
    final_amount INT NOT NULL,
    result_status VARCHAR(10) NOT NULL,
    created_at TIMESTAMP NOT NULL DEFAULT NOW(),

    CONSTRAINT res_game_fk
        FOREIGN KEY (game_id)
        REFERENCES game(id)
        ON DELETE CASCADE,

    CONSTRAINT res_user_fk
        FOREIGN KEY (user_id)
        REFERENCES app_user(id)
        ON DELETE CASCADE,

    CONSTRAINT res_result_chk
        CHECK (result_status IN ('WIN', 'LOSE', 'BANKRUPT')),

    CONSTRAINT res_rank_chk
        CHECK (rank >= 1),

    CONSTRAINT res_final_amount_chk
        CHECK (final_amount >= 0)
);
COMMIT;