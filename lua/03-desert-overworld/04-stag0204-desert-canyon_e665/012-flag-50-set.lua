-- gene11.lua
-- Runs when enemy group 11 is finished: if flag 49 is on and flag 50 is still off, switches both scorpion gates,
-- makes their invisible walls passable, and sets flag 50 so that this is done only once.
if be:FLGisOn(49) == 1 and be:FLGisOn(50) == 0 then
    be:sd("MODELCTRL", "g_scorpiongatez02", 0, "SQ_SWON")
    be:sd("MODELCTRL", "g_scorpiongatez02", 1, "SQ_SWON")
    be:sd("HITLANDMODEL", "hitscorpiongatez020", 0, "OFFHIT")
    be:sd("HITLANDMODEL", "hitscorpiongatez021", 0, "OFFHIT")
    be:FLGset(50, 1)
end
