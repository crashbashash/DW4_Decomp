-- ded_g_dcellwall.lua
-- Runs when the cell wall (g_dcellwall) is destroyed and sets flag 115, so that the wall is not put up again when the
-- stage is next loaded.
be:FLGset(115, 1)
