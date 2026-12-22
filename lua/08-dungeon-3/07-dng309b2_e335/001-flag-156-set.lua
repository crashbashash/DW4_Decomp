-- ded_g_dcellwall.lua
-- When the cell wall (g_dcellwall) is destroyed, sets flag 156, so that the wall is not put up again the next time
-- the stage starts.
be:FLGset(156, 1)
