-- ded_g_d2dktower.lua
-- When the dark tower is destroyed, sets flag 127. From then on enemy groups 7, 12, 13 and 14 no longer restart when
-- they are finished, and the tower does not appear again on later visits.
be:FLGset(127, 1)
