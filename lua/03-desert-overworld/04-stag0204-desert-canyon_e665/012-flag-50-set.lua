-- gene11.lua
-- Runs when enemy group 11 is finished; matf00.lua starts that group at the scorpion gates once flag 49 is on. Opens
-- the way through both gates and sets flag 50, so that this is done only once and gate 1 stands open on later visits.
-- No script of this stage sets flag 49; what it records is not known.

-- Flag 49 is also what makes the four cannons stand here and group 11 start. Flag 50: the fight at the gates is won.
if be:FLGisOn(49) == 1 and be:FLGisOn(50) == 0 then
    -- SQ_SWON opens a gate: matf00.lua shuts gate 0 with SQ_SWOF and makes its invisible wall solid.
    be:sd("MODELCTRL", "g_scorpiongatez02", 0, "SQ_SWON")
    be:sd("MODELCTRL", "g_scorpiongatez02", 1, "SQ_SWON")
    -- The invisible walls of gates 0 and 1: from now on players can pass.
    be:sd("HITLANDMODEL", "hitscorpiongatez020", 0, "OFFHIT")
    be:sd("HITLANDMODEL", "hitscorpiongatez021", 0, "OFFHIT")
    -- With flag 50 on, matf00.lua no longer shuts gate 0, and start.lua sets up gate 1 as already open.
    be:FLGset(50, 1)
end
