-- gene08.lua
-- When enemy group 8 is finished, opens doors 3 and 4 and makes the g_dcap objects 38 to 41, flat lids over squares
-- of the floor plan, break up and vanish. Sets flag 141 (group 8 finished): the fight does not start again, and on
-- later visits door 4 is already open and the lids are not put there.
local local_0
-- Door 3 was shut by matg08.lua when the fight began. start.lua always opens it when the stage is loaded, and with
-- flag 141 on it is not shut again.
be:sd("MODELCTRL", "g_d4door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
-- Door 4 is opened only by this victory; on later visits start.lua opens it at once if flag 141 is on.
be:sd("MODELCTRL", "g_d4door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:FLGset(141, 1)
for i = 38, 41 do
    be:sd("MODELCTRL", "g_dcap", i, "SQ_DDMG", 30)
end
