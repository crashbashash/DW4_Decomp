-- n_dorumon_00n.lua
-- Trade talk of the first Dorumon (copy 0) on the lowest difficulty (n = normal), started by hit_n_dorumon.lua when a
-- player addresses him. He looks for key item 11, the Strange Figurine, then for four armors and six weapons of
-- player 1, and offers a fixed weapon or armor for the first one found. If the player accepts, itemchange40.lua
-- carries out the trade; with nothing to trade he only talks.

-- g_SItem... is the item he wants and takes, g_TItem... the one he gives (table and row). The exchange script reads
-- them. 0 means no trade was found.
g_SItemDB = 0
funcOpenMessage("talk", "n_dorumon", "ドルモン")
if be:SYSctlFlagFolder("IS", 11) == 1 then
    -- Wants the Strange Figurine (key item 11, kept for the whole party), gives Dyno Tooth beta.
    mswk61145 = "TALKFONT02/font00/I<178>"
    funcOneMessage(mswk61145)
    mswk61146 = "TALKFONT02/font00/I<200>"
    funcOneMessage(mswk61146)
    g_SItemDB = "impItem"
    g_SItemID = 11
    g_TItemDB = "weapon"
    g_TItemID = 51
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 24, 0, 0) == 1 then
    -- Wants Beast Board alpha (armor2 holds the Boards), gives Dyno Tooth gamma.
    mswk61147 = "TALKFONT02/font00/I<201>"
    funcOneMessage(mswk61147)
    mswk61148 = "TALKFONT02/font00/I<202>"
    funcOneMessage(mswk61148)
    g_SItemDB = "armor2"
    g_SItemID = 24
    g_TItemDB = "weapon"
    g_TItemID = 52
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 18, 0, 0) == 1 then
    -- Wants Dark Board alpha, gives Pain Scimitar alpha.
    mswk61149 = "TALKFONT02/font00/I<203>"
    funcOneMessage(mswk61149)
    mswk61150 = "TALKFONT02/font00/I<204>"
    funcOneMessage(mswk61150)
    g_SItemDB = "armor2"
    g_SItemID = 18
    g_TItemDB = "weapon"
    g_TItemID = 230
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 0, 0, 0) == 1 then
    -- Wants Achilles Board alpha, gives Van Blade beta.
    mswk61151 = "TALKFONT02/font00/I<205>"
    funcOneMessage(mswk61151)
    mswk61152 = "TALKFONT02/font00/I<206>"
    funcOneMessage(mswk61152)
    g_SItemDB = "armor2"
    g_SItemID = 0
    g_TItemDB = "weapon"
    g_TItemID = 6
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 30, 0, 0) == 1 then
    -- Wants EXP Board alpha, gives Blaster Gun gamma.
    mswk61153 = "TALKFONT02/font00/I<207>"
    funcOneMessage(mswk61153)
    mswk61154 = "TALKFONT02/font00/I<208>"
    funcOneMessage(mswk61154)
    g_SItemDB = "armor2"
    g_SItemID = 30
    g_TItemDB = "weapon"
    g_TItemID = 212
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 26, 0, 0) == 1 then
    -- Wants Long Sword beta, gives Ice Board alpha.
    mswk61155 = "TALKFONT02/font00/I<209>"
    funcOneMessage(mswk61155)
    mswk61156 = "TALKFONT02/font00/I<210>"
    funcOneMessage(mswk61156)
    g_SItemDB = "weapon"
    g_SItemID = 26
    g_TItemDB = "armor2"
    g_TItemID = 12
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 76, 0, 0) == 1 then
    -- Wants Kamikiri Maru beta, gives Cipher Core beta (armor1 holds the Cores).
    mswk61157 = "TALKFONT02/font00/I<190>"
    funcOneMessage(mswk61157)
    mswk61158 = "TALKFONT02/font00/I<211>"
    funcOneMessage(mswk61158)
    g_SItemDB = "weapon"
    g_SItemID = 76
    g_TItemDB = "armor1"
    g_TItemID = 10
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 176, 0, 0) == 1 then
    -- Wants Mighty Talon beta, gives Fire Board alpha.
    mswk61159 = "TALKFONT02/font00/I<212>"
    funcOneMessage(mswk61159)
    mswk61160 = "TALKFONT02/font00/I<213>"
    funcOneMessage(mswk61160)
    g_SItemDB = "weapon"
    g_SItemID = 176
    g_TItemDB = "armor2"
    g_TItemID = 9
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 50, 0, 0) == 1 then
    -- Wants Dyno Tooth alpha, gives Long Sword gamma.
    mswk61161 = "TALKFONT02/font00/I<214>"
    funcOneMessage(mswk61161)
    mswk61162 = "TALKFONT02/font00/I<215>"
    funcOneMessage(mswk61162)
    g_SItemDB = "weapon"
    g_SItemID = 50
    g_TItemDB = "weapon"
    g_TItemID = 27
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 37, 0, 0) == 1 then
    -- Wants Victor Sword gamma, gives Achilles Board beta.
    mswk61163 = "TALKFONT02/font00/I<216>"
    funcOneMessage(mswk61163)
    mswk61164 = "TALKFONT02/font00/I<217>"
    funcOneMessage(mswk61164)
    g_SItemDB = "weapon"
    g_SItemID = 37
    g_TItemDB = "armor2"
    g_TItemID = 1
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 202, 0, 0) == 1 then
    -- Wants Beam Magnum gamma, gives Mana Board alpha.
    mswk61165 = "TALKFONT02/font00/I<218>"
    funcOneMessage(mswk61165)
    mswk61166 = "TALKFONT02/font00/I<191>"
    funcOneMessage(mswk61166)
    g_SItemDB = "weapon"
    g_SItemID = 202
    g_TItemDB = "armor2"
    g_TItemID = 36
else
    -- None of the items is there: two pages, and the talk ends.
    mswk61167 = "TALKFONT02/font00/I<196>"
    funcOneMessage(mswk61167)
    mswk61168 = "TALKFONT02/font00/I<197>"
    funcOneMessage(mswk61168)
    funcCloseMessage("talk", "n_dorumon", "ドルモン")
end
-- A trade was found: the player accepts (first line) or declines (second line).
if g_SItemDB ~= 0 then
    mswk61169 = "TALKFONT02/font01/I<71>"
    mswk61170 = "TALKFONT02/font02/I<72>"
    mswk61171 = "TALKFONT02/font00/I<198>"
    mswk61172 = "TALKFONT02/font00/I<199>"
    funcChoiceMessage(mswk61169, mswk61170)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    be:DMcase(0)
    funcOneMessage(mswk61171)
    -- The exchange script for Dorumon: takes the one item, gives the other and sets flag 388 (the middle of the quest
    -- Trader Hall).
    be:DMsetLua("itemchange40.lua")
    be:DMcase(1)
    funcOneMessage(mswk61172)
    funcCloseMessage("talk", "n_dorumon", "ドルモン")
    be:DMswtEnd()
end
be:DMrun()
