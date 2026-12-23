-- bck_e_skulgrey.lua
-- Called by SkullGreymon's attack sequence SQ_ATCK1 to choose what the boss does next. While both x_015factn06a
-- objects (0 and 1) are there he stands still; otherwise he plays SQ_ATMAP, which makes him take up his usual way of
-- attacking again.

-- The x_015factn06a objects are effects or bullets that break up when they touch something. Whether this attack makes
-- them, and why he waits only while both are there, is not known.
if be:MDLisLive("x_015factn06a", 0) == 1 and be:MDLisLive("x_015factn06a", 1) == 1 then
    be:sd("MODELCTRL", "e_skulgrey", 0, "SQ_WAIT", 0)
else
    -- SQ_ATMAP shows no movement of its own; it only sets his way of attacking back to the usual one.
    be:sd("MODELCTRL", "e_skulgrey", 0, "SQ_ATMAP", 0)
end
