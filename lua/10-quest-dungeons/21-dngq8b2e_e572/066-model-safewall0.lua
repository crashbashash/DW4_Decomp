-- matt08.lua
-- Opens the invisible wall 'safewall0' while all players stand in the area, and makes it solid again as soon as one
-- of them is missing.
if be:MATisAllPlayer() == 1 then
    be:sd("HITLANDMODEL", "safewall0", 0, "OFFHIT")
else
    be:sd("HITLANDMODEL", "safewall0", 0, "ONHIT")
end
