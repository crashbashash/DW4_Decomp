-- matt24.lua
-- Runs when a player enters or leaves its area: makes the invisible wall 'safewall1' solid while somebody is in the
-- area and passable again when nobody is. The stage starts with the wall passable; matt25.lua does the same with
-- 'safewall0'. Where the wall stands and what it keeps the players from is not known.
if be:MATisPlayer() == 1 then
    be:sd("HITLANDMODEL", "safewall1", 0, "ONHIT")
else
    be:sd("HITLANDMODEL", "safewall1", 0, "OFFHIT")
end
