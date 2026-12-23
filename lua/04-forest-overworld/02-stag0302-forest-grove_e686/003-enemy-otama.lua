-- mate00.lua
-- Starts the timed fight at the Stone Circle when all players stand in the area while flag 64 (the quest is armed) is
-- on. The usual enemies vanish, the circle gate shuts, and eight Gekomon come in and summon enemies while the orb
-- runs as the timer. Group 139 is the first wave; winning is handled in gene151.lua, running out of time in
-- tim_g_orbz03.lua.
mswk60000 = "TALKFONT01/font00/I<17>"
mswk60001 = "TALKFONT01/font00/I<18>"
local local_0
-- The HP of all players together; 0 means the whole party is down, and then nothing starts.
local total = 0
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        total = total + be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
    end
end
-- Flag 64: the fight is armed. No script of this stage sets it to 1. A count of 0 or less means that no scene is
-- playing.
if be:MATisAllPlayer() == 1 and total ~= 0 and be:FLGisOn(64) == 1 and be:DMgetCount() <= 0 then
    -- -1: no scene, but a shop or status window is open. It is closed first, and the scene waits until it is gone.
    if be:DMgetCount() == -1 then
        be:sd("SUBWND", nil, -1, "REMOVE")
        be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
    end
    -- The player the message window is for; 0 is player 1.
    g_messPlayerNo = 0
    -- Off from now on, so the fight does not start again, whether it is won or lost.
    be:FLGset(64, 0)
    -- The stage's usual enemy groups: stop them and take their living enemies away, so that only the summoned ones
    -- are fought.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-02")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-168")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-19")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-25")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-29")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-31")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-33")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-40")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-51")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-55")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-63")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-71")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-74")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-77")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-80")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-83")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-87")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-90")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-92")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-99")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-110")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-173")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-a00")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-a01")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-a02")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-a03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-a04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-a05")
    -- Players and enemies stand still during the scene.
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    -- Shuts the party in: the invisible wall at the circle gate is on, the gate closes, and the scene waits until it
    -- has closed.
    be:DMsetSD("HITLANDMODEL", "hitcirclegatez03", 0, "ONHIT")
    be:DMsetSD("MODELCTRL", "g_circlegatez03", 0, "SQ_SWOF")
    be:DMchkSD("MODELCTRL", "g_circlegatez03", 0, "ISSEQNAME", "SQ_SWOF", "==0")
    be:DMchkSD("MODELCTRL", "g_circlegatez03", 0, "ISSEQNAME", "SQ_SWOF", "!=0")
    -- Two messages with the rules: beat everything the eight Gekomon summon in time; the orb in the middle fills with
    -- red as the timer.
    funcOpenMessage("mess")
    funcOneMessage(mswk60000)
    funcCloseMessage("mess", "demo")
    funcOpenMessage("mess")
    funcOneMessage(mswk60001)
    funcCloseMessage("mess", "demo")
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
    -- Plays the sound QS_ALLKI; how it sounds is not known from the scripts.
    be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_ALLKI")
    -- Gekomon 1 to 8 appear in a ring around the orb, two on each side. Copy 0 is the guard, who is not part of this.
    be:DMsetSD("MODELCTRL", "n_gekoa", 1, "GENERATE", "SQ_ENTR/V<-505,30,185>/V<7.019,180,0>", 5)
    be:DMsetSD("MODELCTRL", "n_gekoa", 2, "GENERATE", "SQ_ENTR/V<-485,30,185>/V<7.019,180,0>", 75)
    be:DMsetSD("MODELCTRL", "n_gekoa", 3, "GENERATE", "SQ_ENTR/V<-475,30,195>/V<0,90,0>", 5)
    be:DMsetSD("MODELCTRL", "n_gekoa", 4, "GENERATE", "SQ_ENTR/V<-475,30,215>/V<0,90,0>", 75)
    be:DMsetSD("MODELCTRL", "n_gekoa", 5, "GENERATE", "SQ_ENTR/V<-485,30,225>/V<0,0,0>", 5)
    be:DMsetSD("MODELCTRL", "n_gekoa", 6, "GENERATE", "SQ_ENTR/V<-505,30,225>/V<0,0,0>", 75)
    be:DMsetSD("MODELCTRL", "n_gekoa", 7, "GENERATE", "SQ_ENTR/V<-515,30,215>/V<0,-90,0>", 5)
    be:DMsetSD("MODELCTRL", "n_gekoa", 8, "GENERATE", "SQ_ENTR/V<-515,30,195>/V<0,-90,0>", 75)
    be:DMchkSD("MODELCTRL", "n_gekoa", 8, "ISRUN", "==0")
    -- All eight begin to summon.
    be:DMsetSD("MODELCTRL", "n_gekoa", 1, "SQ_SUMN", 15)
    be:DMsetSD("MODELCTRL", "n_gekoa", 2, "SQ_SUMN", 15)
    be:DMsetSD("MODELCTRL", "n_gekoa", 3, "SQ_SUMN", 15)
    be:DMsetSD("MODELCTRL", "n_gekoa", 4, "SQ_SUMN", 15)
    be:DMsetSD("MODELCTRL", "n_gekoa", 5, "SQ_SUMN", 15)
    be:DMsetSD("MODELCTRL", "n_gekoa", 6, "SQ_SUMN", 15)
    be:DMsetSD("MODELCTRL", "n_gekoa", 7, "SQ_SUMN", 15)
    be:DMsetSD("MODELCTRL", "n_gekoa", 8, "SQ_SUMN", 15)
    -- Starts the timer: the orb's sequence SQ_SWON calls syc_g_orbz03.lua at four stages and tim_g_orbz03.lua when
    -- time is up.
    be:DMsetSD("MODELCTRL", "g_orbz03", 0, "SQ_SWON", 20)
    be:DMsetSD("MODELCTRL", "g_orb2z03", 0, "SQ_SWON", 20)
    -- First wave. When 139 is finished group 131 follows, then one of five groups s01 to s05 at random, with
    -- Tonogekomon's HP bar.
    be:DMsetSD("GENERATER", nil, -1, "START", "GENE-139", 15)
    -- Waits until the first Otama is there; then everybody may move again.
    be:DMchkSD("MODELCTRL", "e_otama", -1, "ISRUN", "==0")
    be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL")
    be:DMrun()
end
