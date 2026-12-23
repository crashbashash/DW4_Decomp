-- mate00.lua
-- Exit to the Security Area: when all players stand in this area, sets flag 336 and, if no scene is playing, asks
-- whether to go to the neighbouring lobby stage stagML12, at entrance 5. No script of this stage asks for flag 336
-- except this one, before setting it.

-- How the party leaves the stage; other values are 'run' and 'stay'. How 'trans' looks is not shown here.
g_StChangeKind = "trans"
if be:MATisAllPlayer() == 1 then
    -- Flag 336: all players have stood at this exit once. It is set even if a scene is playing or they then decline;
    -- what it changes elsewhere is not known.
    if be:FLGisOn(336) == 0 then
        be:FLGset(336, 1)
    end
    if be:DMgetCount() == 0 then
        mswk70049 = "STCHGFONT00/font00/I<47>"
        -- Stage, entrance and question, which names the Security Area. What the last value, 2, stands for is not
        -- known.
        funcStageChange("stagML12", 5, mswk70049, 2)
    end
end
