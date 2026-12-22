-- matt16.lua
-- Lets the players pass the invisible safety wall 0 only while all of them stand in the area; otherwise the wall is
-- solid.
if be:MATisAllPlayer() == 1 then
    be:sd("HITLANDMODEL", "safewall0", 0, "OFFHIT")
else
    be:sd("HITLANDMODEL", "safewall0", 0, "ONHIT")
end
