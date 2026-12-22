-- gene02.lua
-- When enemy group 2 is finished, opens doors 0 to 3 and makes the four invisible walls at the doors passable. Sets
-- flag 212, which the stage's start reads to show doors as already open.
for i = 0, 3 do
    be:sd("MODELCTRL", "g_d4door", i, "SQ_SWON", 30)
end
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:FLGset(212, 1)
