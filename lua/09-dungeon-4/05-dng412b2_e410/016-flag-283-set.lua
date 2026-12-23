-- ded_g_d4bkwall.lua
-- Called from the breaking sequence of the wall that can be broken. Takes away the nine g_dcap objects, the flat lids
-- that hide the room behind it, and sets flag 283, so that the stage's start does not place the lids again.
local local_0
-- Flag 283: the wall is broken and the room behind it is open to view.
be:FLGset(283, 1)
-- Copies 0 to 8 of the lid, each over one square of the floor plan, vanish together with the wall.
for ramNo = 0, 8 do
    be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
end
-- A global that lasts until the stage is left. What it is used for is not known.
g_dcap = 1
