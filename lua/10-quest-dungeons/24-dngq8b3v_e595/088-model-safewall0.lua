-- matt25.lua
-- Makes the invisible wall safewall0 solid while a player is in the area, and passable again when nobody is. Runs
-- when a player enters or leaves the area. Where the wall stands and what it protects from is not known.
if be:MATisPlayer() == 1 then
    be:sd("HITLANDMODEL", "safewall0", 0, "ONHIT")
else
    be:sd("HITLANDMODEL", "safewall0", 0, "OFFHIT")
end
