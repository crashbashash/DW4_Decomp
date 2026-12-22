-- hit_g_dbutton1.lua
-- Runs when a button g_dbutton1 is hit: button 0 opens door 5 and shortly afterwards makes its invisible wall
-- passable; other copies of the button do nothing.
if be:MDLgetRamNo() == 0 then
    be:sd("MODELCTRL", "g_d4door", 5, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
end
