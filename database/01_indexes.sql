BEGIN;

-- =========================
-- TABLE GAME
-- =========================

-- recherche rapide des parties par statut (LOBBY / IN_GAME / FINISHED)
CREATE INDEX IF NOT EXISTS idx_game_status
  ON game(status);

-- recherche des parties creees par un utilisateur
CREATE INDEX IF NOT EXISTS idx_game_creator_id
  ON game(creator_id);

-- jointure rapide avec la table skin (board)
CREATE INDEX IF NOT EXISTS idx_game_board_skin_id
  ON game(board_skin_id);


-- =========================
-- TABLE GAME_PLAYER
-- =========================

-- jointure rapide pour voir toutes les parties d'un joueur
CREATE INDEX IF NOT EXISTS idx_game_player_user_id
  ON game_player(user_id);

-- jointure rapide sur le skin de la piece
CREATE INDEX IF NOT EXISTS idx_game_player_piece_skin_id
  ON game_player(piece_skin_id);


-- =========================
-- TABLE GAME_SAVE
-- =========================

-- recherche rapide des sauvegardes d'une partie
CREATE INDEX IF NOT EXISTS idx_game_save_game_id
  ON game_save(game_id);


-- =========================
-- TABLE RESULT
-- =========================

-- resultats d'une partie
CREATE INDEX IF NOT EXISTS idx_result_game_id
  ON result(game_id);

-- resultats d'un joueur
CREATE INDEX IF NOT EXISTS idx_result_user_id
  ON result(user_id);


COMMIT;