-- n_dorumon_00n.lua
-- Trade talk of the first Dorumon (copy 0) on normal difficulty, started by hit_n_dorumon.lua. He offers a fixed
-- weapon, board or core for the first thing on his list that is found: the Strange Figurine (key item 11), then four
-- boards and six weapons of player 1. If the player accepts, itemchange40.lua makes the exchange; with nothing to
-- trade he only says so.

-- What he asks for (g_SItem...) and gives (g_TItem...): table and row, read later by the exchange script. 0 means no
-- trade was found.
g_SItemDB = 0
funcOpenMessage("talk", "n_dorumon", "ドルモン")
if be:SYSctlFlagFolder("IS", 11) == 1 then
    mswk61145 = "TALKFONT02/font00/I<178>"
    funcOneMessage(mswk61145)
    mswk61146 = "TALKFONT02/font00/I<200>"
    funcOneMessage(mswk61146)
    -- The Strange Figurine, a key item of the whole party, for a Dyno Tooth beta.
    g_SItemDB = "impItem"
    g_SItemID = 11
    g_TItemDB = "weapon"
    g_TItemID = 51
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 24, 0, 0) == 1 then
    mswk61147 = "TALKFONT02/font00/I<201>"
    funcOneMessage(mswk61147)
    mswk61148 = "TALKFONT02/font00/I<202>"
    funcOneMessage(mswk61148)
    -- Beast Board alpha for Dyno Tooth gamma. The table armor2 holds the boards.
    g_SItemDB = "armor2"
    g_SItemID = 24
    g_TItemDB = "weapon"
    g_TItemID = 52
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 18, 0, 0) == 1 then
    mswk61149 = "TALKFONT02/font00/I<203>"
    funcOneMessage(mswk61149)
    mswk61150 = "TALKFONT02/font00/I<204>"
    funcOneMessage(mswk61150)
    -- Dark Board alpha for Pain Scimitar alpha.
    g_SItemDB = "armor2"
    g_SItemID = 18
    g_TItemDB = "weapon"
    g_TItemID = 230
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 0, 0, 0) == 1 then
    mswk61151 = "TALKFONT02/font00/I<205>"
    funcOneMessage(mswk61151)
    mswk61152 = "TALKFONT02/font00/I<206>"
    funcOneMessage(mswk61152)
    -- Achilles Board alpha for Van Blade beta.
    g_SItemDB = "armor2"
    g_SItemID = 0
    g_TItemDB = "weapon"
    g_TItemID = 6
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 30, 0, 0) == 1 then
    mswk61153 = "TALKFONT02/font00/I<207>"
    funcOneMessage(mswk61153)
    mswk61154 = "TALKFONT02/font00/I<208>"
    funcOneMessage(mswk61154)
    -- EXP Board alpha for Blaster Gun gamma.
    g_SItemDB = "armor2"
    g_SItemID = 30
    g_TItemDB = "weapon"
    g_TItemID = 212
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 26, 0, 0) == 1 then
    mswk61155 = "TALKFONT02/font00/I<209>"
    funcOneMessage(mswk61155)
    mswk61156 = "TALKFONT02/font00/I<210>"
    funcOneMessage(mswk61156)
    -- Long Sword beta for Ice Board alpha.
    g_SItemDB = "weapon"
    g_SItemID = 26
    g_TItemDB = "armor2"
    g_TItemID = 12
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 76, 0, 0) == 1 then
    mswk61157 = "TALKFONT02/font00/I<190>"
    funcOneMessage(mswk61157)
    mswk61158 = "TALKFONT02/font00/I<211>"
    funcOneMessage(mswk61158)
    -- Kamikiri Maru beta for Cipher Core beta. The table armor1 holds the cores.
    g_SItemDB = "weapon"
    g_SItemID = 76
    g_TItemDB = "armor1"
    g_TItemID = 10
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 176, 0, 0) == 1 then
    mswk61159 = "TALKFONT02/font00/I<212>"
    funcOneMessage(mswk61159)
    mswk61160 = "TALKFONT02/font00/I<213>"
    funcOneMessage(mswk61160)
    -- Mighty Talon beta for Fire Board alpha.
    g_SItemDB = "weapon"
    g_SItemID = 176
    g_TItemDB = "armor2"
    g_TItemID = 9
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 50, 0, 0) == 1 then
    mswk61161 = "TALKFONT02/font00/I<214>"
    funcOneMessage(mswk61161)
    mswk61162 = "TALKFONT02/font00/I<215>"
    funcOneMessage(mswk61162)
    -- Dyno Tooth alpha for Long Sword gamma.
    g_SItemDB = "weapon"
    g_SItemID = 50
    g_TItemDB = "weapon"
    g_TItemID = 27
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 37, 0, 0) == 1 then
    mswk61163 = "TALKFONT02/font00/I<216>"
    funcOneMessage(mswk61163)
    mswk61164 = "TALKFONT02/font00/I<217>"
    funcOneMessage(mswk61164)
    -- Victor Sword gamma for Achilles Board beta.
    g_SItemDB = "weapon"
    g_SItemID = 37
    g_TItemDB = "armor2"
    g_TItemID = 1
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 202, 0, 0) == 1 then
    mswk61165 = "TALKFONT02/font00/I<218>"
    funcOneMessage(mswk61165)
    mswk61166 = "TALKFONT02/font00/I<191>"
    funcOneMessage(mswk61166)
    -- Beam Magnum gamma for Mana Board alpha.
    g_SItemDB = "weapon"
    g_SItemID = 202
    g_TItemDB = "armor2"
    g_TItemID = 36
else
    -- Nothing on the list was found: he says so and the window closes.
    mswk61167 = "TALKFONT02/font00/I<196>"
    funcOneMessage(mswk61167)
    mswk61168 = "TALKFONT02/font00/I<197>"
    funcOneMessage(mswk61168)
    funcCloseMessage("talk", "n_dorumon", "ドルモン")
end
-- A trade was found: the player chooses whether to accept it.
if g_SItemDB ~= 0 then
    mswk61169 = "TALKFONT02/font01/I<71>"
    mswk61170 = "TALKFONT02/font02/I<72>"
    mswk61171 = "TALKFONT02/font00/I<198>"
    mswk61172 = "TALKFONT02/font00/I<199>"
    funcChoiceMessage(mswk61169, mswk61170)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    be:DMcase(0)
    funcOneMessage(mswk61171)
    -- Accepted: Dorumon's exchange script swaps the items and closes the window itself.
    be:DMsetLua("itemchange40.lua")
    be:DMcase(1)
    funcOneMessage(mswk61172)
    funcCloseMessage("talk", "n_dorumon", "ドルモン")
    be:DMswtEnd()
end
be:DMrun()
