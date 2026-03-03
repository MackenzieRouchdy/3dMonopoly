BEGIN;

-- =========================================================
-- SKINS
-- =========================================================

INSERT INTO skin (code, skin_type, name) VALUES
('PIECE_DOG', 'PIECE', 'Dog'),
('PIECE_CAR', 'PIECE', 'Car'),
('PIECE_HAT', 'PIECE', 'Hat'),
('PIECE_SHIP', 'PIECE', 'Ship'),
('BOARD_CLASSIC', 'BOARD', 'Classic Board'),
('BOARD_DARK', 'BOARD', 'Dark Edition')
ON CONFLICT DO NOTHING;


-- =========================================================
-- USERS
-- =========================================================

INSERT INTO app_user (user_name, password_hash) VALUES
('alice', 'hash_alice'),
('bob', 'hash_bob'),
('charlie', 'hash_charlie'),
('diana', 'hash_diana'),
('eric', 'hash_eric')
ON CONFLICT DO NOTHING;


-- =========================================================
-- GAME 1 (FINISHED)
-- =========================================================

INSERT INTO game (code, status, creator_id, board_skin_id)
VALUES (
  'GAME001',
  'FINISHED',
  (SELECT id FROM app_user WHERE user_name = 'alice'),
  (SELECT id FROM skin WHERE code = 'BOARD_CLASSIC')
)
ON CONFLICT DO NOTHING;


-- =========================================================
-- GAME 2 (IN_GAME)
-- =========================================================

INSERT INTO game (code, status, creator_id, board_skin_id)
VALUES (
  'GAME002',
  'IN_GAME',
  (SELECT id FROM app_user WHERE user_name = 'bob'),
  (SELECT id FROM skin WHERE code = 'BOARD_DARK')
)
ON CONFLICT DO NOTHING;


-- =========================================================
-- GAME_PLAYER (4 joueurs par partie)
-- =========================================================

-- GAME001
INSERT INTO game_player (game_id, user_id, player_order, is_host, piece_skin_id)
SELECT g.id, u.id, ord, (ord = 1),
       (SELECT id FROM skin WHERE skin_type = 'PIECE' ORDER BY id LIMIT 1 OFFSET ord-1)
FROM game g
JOIN LATERAL (
  SELECT id, row_number() OVER () AS ord
  FROM app_user
  ORDER BY id
  LIMIT 4
) u ON true
WHERE g.code = 'GAME001'
ON CONFLICT DO NOTHING;


-- GAME002
INSERT INTO game_player (game_id, user_id, player_order, is_host, piece_skin_id)
SELECT g.id, u.id, ord, (ord = 1),
       (SELECT id FROM skin WHERE skin_type = 'PIECE' ORDER BY id LIMIT 1 OFFSET ord-1)
FROM game g
JOIN LATERAL (
  SELECT id, row_number() OVER () AS ord
  FROM app_user
  ORDER BY id DESC
  LIMIT 4
) u ON true
WHERE g.code = 'GAME002'
ON CONFLICT DO NOTHING;


-- =========================================================
-- GAME_SAVE (quelques tours)
-- =========================================================

INSERT INTO game_save (game_id, turn_number, state_json)
SELECT g.id, t,
       jsonb_build_object(
         'turn', t,
         'bank', 10000 - t*200,
         'active_player', (t % 4) + 1
       )
FROM game g,
generate_series(1, 5) t
WHERE g.code = 'GAME002'
ON CONFLICT DO NOTHING;


-- =========================================================
-- RESULT (GAME001 uniquement car FINISHED)
-- =========================================================

INSERT INTO result (game_id, user_id, rank, final_amount, result_status)
SELECT g.id, gp.user_id,
       gp.player_order,
       1500 - (gp.player_order * 200),
       CASE
         WHEN gp.player_order = 1 THEN 'WIN'
         WHEN gp.player_order = 4 THEN 'BANKRUPT'
         ELSE 'LOSE'
       END
FROM game g
JOIN game_player gp ON gp.game_id = g.id
WHERE g.code = 'GAME001'
ON CONFLICT DO NOTHING;

COMMIT;