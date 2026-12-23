-- start.lua
-- Prepares the digivolution scene once the files are loaded: places the background, effects and the hidden old and
-- new Digimon, full screen for one change or one set per player for several, with a closed panel for players without
-- a change. Clears flag 364; no script of this stage asks for it, and its meaning is not known.

-- Flag 364 is a story flag used outside this stage too; what it stands for is not known.
be:FLGset(364, 0)
funcStartLayerSet()
-- The cover over the picture starts black; first.lua lights it up again. Copy 4 of each model is the full-screen one,
-- copies 0 to 3 belong to players 1 to 4.
be:sd("MODELCTRL", "i_evowipe", 4, "GENERATE", "SQ_BLOUT00/V<0.0,0.0,0.0>/V<0,0,0>")
-- Number of players in the game; first.lua uses it too.
g_joincount = 0
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        g_joincount = g_joincount + 1
    end
end
-- One player alone: his change fills the screen. g_oldNameP1 is the form he had before the lab, g_nowNameP1 his
-- present one.
if g_joincount == 1 then
    -- g_changebg is the background behind the old Digimon; first.lua replaces it with g_changebg2 for the new one.
    be:sd("MODELCTRL", "g_changebg", 4, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
    -- i_evoline is a screen element that first.lua closes when the old Digimon has gone; what it looks like is not
    -- known.
    be:sd("MODELCTRL", "i_evoline", 4, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
    -- g_dchange is the effect played between the old and the new Digimon, just before the white flash.
    be:sd("MODELCTRL", "g_dchange", 4, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
    -- Both Digimon wait hidden until first.lua lets them appear.
    be:sd("MODELCTRL", g_oldNameP1, 4, "GENERATE", "SQ_HIDE/V<0.0,0.0,0.0>/V<0,0,0>")
    be:sd("MODELCTRL", g_nowNameP1, 4, "GENERATE", "SQ_HIDE/V<0.0,0.0,0.0>/V<0,0,0>")
-- Several players, but only one changes: also full screen. g_evocount is not set here; it is the number of players
-- whose form changed.
elseif g_evocount == 1 then
    be:sd("MODELCTRL", "g_changebg", 4, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
    be:sd("MODELCTRL", "i_evoline", 4, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dchange", 4, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
    -- Different old and new names mark the player who changes.
    if g_oldNameP1 ~= g_nowNameP1 then
        be:sd("MODELCTRL", g_oldNameP1, 4, "GENERATE", "SQ_HIDE/V<0.0,0.0,0.0>/V<0,0,0>")
        be:sd("MODELCTRL", g_nowNameP1, 4, "GENERATE", "SQ_HIDE/V<0.0,0.0,0.0>/V<0,0,0>")
    elseif g_oldNameP2 ~= g_nowNameP2 then
        be:sd("MODELCTRL", g_oldNameP2, 4, "GENERATE", "SQ_HIDE/V<0.0,0.0,0.0>/V<0,0,0>")
        be:sd("MODELCTRL", g_nowNameP2, 4, "GENERATE", "SQ_HIDE/V<0.0,0.0,0.0>/V<0,0,0>")
    elseif g_oldNameP3 ~= g_nowNameP3 then
        be:sd("MODELCTRL", g_oldNameP3, 4, "GENERATE", "SQ_HIDE/V<0.0,0.0,0.0>/V<0,0,0>")
        be:sd("MODELCTRL", g_nowNameP3, 4, "GENERATE", "SQ_HIDE/V<0.0,0.0,0.0>/V<0,0,0>")
    elseif g_oldNameP4 ~= g_nowNameP4 then
        be:sd("MODELCTRL", g_oldNameP4, 4, "GENERATE", "SQ_HIDE/V<0.0,0.0,0.0>/V<0,0,0>")
        be:sd("MODELCTRL", g_nowNameP4, 4, "GENERATE", "SQ_HIDE/V<0.0,0.0,0.0>/V<0,0,0>")
    end
-- Several changes at once: each player has his own set, with his number as the copy number.
else
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            if playerIndex == 0 then
                if g_oldNameP1 ~= g_nowNameP1 then
                    be:sd("MODELCTRL", "g_changebg", 0, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
                    be:sd("MODELCTRL", "i_evoline", 0, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
                    be:sd("MODELCTRL", "g_dchange", 0, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
                    be:sd("MODELCTRL", g_oldNameP1, 0, "GENERATE", "SQ_HIDE/V<0.0,0.0,0.0>/V<0,0,0>")
                    be:sd("MODELCTRL", g_nowNameP1, 0, "GENERATE", "SQ_HIDE/V<0.0,0.0,0.0>/V<0,0,0>")
                else
                    -- i_evoclose is the closed panel for a player whose form stays the same.
                    be:sd("MODELCTRL", "i_evoclose", 0, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
                end
            elseif playerIndex == 1 then
                if g_oldNameP2 ~= g_nowNameP2 then
                    be:sd("MODELCTRL", "g_changebg", 1, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
                    be:sd("MODELCTRL", "i_evoline", 1, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
                    be:sd("MODELCTRL", "g_dchange", 1, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
                    be:sd("MODELCTRL", g_oldNameP2, 1, "GENERATE", "SQ_HIDE/V<0.0,0.0,0.0>/V<0,0,0>")
                    be:sd("MODELCTRL", g_nowNameP2, 1, "GENERATE", "SQ_HIDE/V<0.0,0.0,0.0>/V<0,0,0>")
                else
                    be:sd("MODELCTRL", "i_evoclose", 1, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
                end
            elseif playerIndex == 2 then
                if g_oldNameP3 ~= g_nowNameP3 then
                    be:sd("MODELCTRL", "g_changebg", 2, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
                    be:sd("MODELCTRL", "i_evoline", 2, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
                    be:sd("MODELCTRL", "g_dchange", 2, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
                    be:sd("MODELCTRL", g_oldNameP3, 2, "GENERATE", "SQ_HIDE/V<0.0,0.0,0.0>/V<0,0,0>")
                    be:sd("MODELCTRL", g_nowNameP3, 2, "GENERATE", "SQ_HIDE/V<0.0,0.0,0.0>/V<0,0,0>")
                else
                    be:sd("MODELCTRL", "i_evoclose", 2, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
                end
            elseif playerIndex == 3 then
                if g_oldNameP4 ~= g_nowNameP4 then
                    be:sd("MODELCTRL", "g_changebg", 3, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
                    be:sd("MODELCTRL", "i_evoline", 3, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
                    be:sd("MODELCTRL", "g_dchange", 3, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
                    be:sd("MODELCTRL", g_oldNameP4, 3, "GENERATE", "SQ_HIDE/V<0.0,0.0,0.0>/V<0,0,0>")
                    be:sd("MODELCTRL", g_nowNameP4, 3, "GENERATE", "SQ_HIDE/V<0.0,0.0,0.0>/V<0,0,0>")
                else
                    be:sd("MODELCTRL", "i_evoclose", 3, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
                end
            end
        -- Places without a player get the closed panel too.
        elseif playerIndex == 0 then
            be:sd("MODELCTRL", "i_evoclose", 0, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
        elseif playerIndex == 1 then
            be:sd("MODELCTRL", "i_evoclose", 1, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
        elseif playerIndex == 2 then
            be:sd("MODELCTRL", "i_evoclose", 2, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
        elseif playerIndex == 3 then
            be:sd("MODELCTRL", "i_evoclose", 3, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
        end
    end
end
