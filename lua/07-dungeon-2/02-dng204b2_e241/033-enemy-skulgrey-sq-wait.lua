-- bck_e_skulgrey.lua
-- Called from SkullGreymon's attack SQ_ATCK1 to choose what he does next. While both copies of x_015factn06a, a
-- bullet or effect that breaks when it lands, are still there, he stands and waits. Otherwise SQ_ATMAP, which shows
-- nothing itself, makes him take up his usual way of attacking again. What the object looks like and why he waits for
-- it is not known.
if be:MDLisLive("x_015factn06a", 0) == 1 and be:MDLisLive("x_015factn06a", 1) == 1 then
    be:sd("MODELCTRL", "e_skulgrey", 0, "SQ_WAIT", 0)
else
    be:sd("MODELCTRL", "e_skulgrey", 0, "SQ_ATMAP", 0)
end
