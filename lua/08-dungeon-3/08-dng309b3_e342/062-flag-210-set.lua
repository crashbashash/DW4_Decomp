-- ded_g_dcellwall.lua
-- When the g_dcellwall object is destroyed, sets flag 210. The stage's start puts this wall in place only while the
-- flag is off, so once destroyed it stays gone.
be:FLGset(210, 1)
