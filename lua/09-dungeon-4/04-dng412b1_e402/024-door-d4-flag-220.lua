-- gene10.lua
-- When enemy group 10 is finished, opens doors 7 to 9 and makes their invisible walls passable. Sets flag 220, so
-- that the group does not come again and the doors are already open on a later visit.
for i = 7, 9 do
    be:sd("MODELCTRL", "g_d4door", i, "SQ_SWON", 30)
end
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT", 45)
be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT", 45)
be:FLGset(220, 1)
