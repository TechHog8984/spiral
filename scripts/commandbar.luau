--!nolint UnknownGlobal
--!nocheck

local Players = game:GetService("Players")
local LocalPlayer = Players.LocalPlayer
local UIS = game:GetService("UserInputService")
local TweenService = game:GetService("TweenService")

xpcall(function()
    local tweeninfo1 = TweenInfo.new(0.5, Enum.EasingStyle.Exponential)

    local gui = Instance.new("ScreenGui")
    gui.Name = "spiralcommandbar"

    local gui_parent = LocalPlayer:FindFirstChild("PlayerGui")

    local genv = getgenv()
    local old = genv.commandbarcleanup
    genv.commandbarcleanup = nil

    if old then xpcall(old, print) end

    local spec_connection
    local connection_list = {}

    local function unspectate()
        if spec_connection then
            spec_connection:Disconnect()
            spec_connection = nil

            local camera = workspace.CurrentCamera

            camera.CameraType = Enum.CameraType.Custom
        end
    end

    genv.commandbarcleanup = function()
        gui:Destroy()
        for _, con in connection_list do
            con:Disconnect()
        end
        unspectate()
    end

    local viewport_size_detection = Instance.new("Frame")
    do
        viewport_size_detection.Parent = gui
        viewport_size_detection.Active = false
        viewport_size_detection.Visible= false
        viewport_size_detection.Size = UDim2.fromScale(1, 1)
    end

    local message_frame_outer = Instance.new("Frame")
    local message_frame_inner = Instance.new("Frame")
    do
    message_frame_outer.Visible = false
    message_frame_outer.Parent = gui
    message_frame_outer.Position = UDim2.new(0.5, -100, 0.5, -120)
    message_frame_outer.Size = UDim2.new(0, 250, 0, 240)

    message_frame_inner.Parent = message_frame_outer
    message_frame_inner.BackgroundColor3 = Color3.new(0, 0, 0)
    message_frame_inner.Size = UDim2.new(1, -6, 1, -6)
    message_frame_inner.Position = UDim2.fromOffset(3, 3)
    end

    local message = Instance.new("TextLabel")
    do
    message.Parent = message_frame_inner
    message.BackgroundTransparency = 1
    message.Size = UDim2.new(1, 0, 1, -20)
    message.Position = UDim2.fromOffset(2, 0)
    message.Text = ""
    message.TextColor3 = Color3.new(1, 1, 1)
    message.TextSize = 13
    message.TextXAlignment = Enum.TextXAlignment.Left
    end

    local function showMessage(content)
        message.Text = content
        task.spawn(function()
            repeat task.wait() until message.TextBounds.Y > 0
            message_frame_outer.Size = UDim2.new(0, message_frame_outer.Size.X.Offset, 0, message.TextBounds.Y + 30)
            message_frame_outer.Visible = true
        end)
    end

    do
    local close = Instance.new("TextButton")
    close.Parent = message_frame_inner
    close.BackgroundColor3 = Color3.new(0.2, 0.2, 0.2)
    close.Size = UDim2.new(1, 0, 0, 20)
    close.Position = UDim2.new(0, 0, 1, -20)
    close.Text = "close"
    close.TextColor3 = Color3.new(1, 1, 1)

    close.MouseButton1Click:Connect(function()
        message_frame_outer.Visible = false
        message.Text = ""
    end)
    end

    local cmd_box_frame_outer = Instance.new("Frame")
    local cmd_box_frame_inner = Instance.new("Frame")
    local cmdBoxFrameSetVisible
    do
    cmd_box_frame_outer.Parent = gui
    cmd_box_frame_outer.Visible = false

    cmd_box_frame_inner.Parent = cmd_box_frame_outer
    cmd_box_frame_inner.BackgroundColor3 = Color3.new(0, 0, 0)
    cmd_box_frame_inner.Size = UDim2.new(1, -6, 1, -6)
    cmd_box_frame_inner.Position = UDim2.fromOffset(3, 3)

    local cmd_box_frame_visible = false

    local cmd_box_frame_pos_visible
    local cmd_box_frame_pos_invisible

    local camera = workspace.CurrentCamera
    local height = 40
    local function update()
        -- local windowsize = getwindowsize()
        local windowsize = camera.ViewportSize

        local ideal = windowsize.X * 0.8
        local min = 100
        local width = math.max(ideal, min)

        local posx = -width / 2
        cmd_box_frame_pos_visible = UDim2.new(0.5, posx, 1, -60)
        cmd_box_frame_pos_invisible = UDim2.new(0.5, posx, 1, 10)

        TweenService:Create(cmd_box_frame_outer, tweeninfo1, {
            Size = UDim2.fromOffset(width, height),
            Position = if cmd_box_frame_visible then cmd_box_frame_pos_visible else cmd_box_frame_pos_invisible,
        }):Play()
    end
    update()

    -- show frame AFTER it has been moved to the hidden position
    TweenService:Create(cmd_box_frame_outer, tweeninfo1, {Visible = true}):Play()

    function cmdBoxFrameSetVisible(visible)
        cmd_box_frame_visible = visible
        update()
    end

    -- FIXME: use camera:GetPropertyChangedSignal("ViewportSize") when it works
    -- camera:GetPropertyChangedSignal("ViewportSize"):Connect(updateCmdBoxFrame)
    viewport_size_detection:GetPropertyChangedSignal("AbsoluteSize"):Connect(update)
    end

    local history = {}
    local history_pos = 1

    local box_focused = false

    local cmd_box = Instance.new("TextBox")
    do
    cmd_box.Parent = cmd_box_frame_inner
    cmd_box.BackgroundColor3 = Color3.new(0, 0, 0)
    cmd_box.Size = UDim2.new(1, -6, 1, 0)
    cmd_box.Position = UDim2.fromOffset(3, 0)
    cmd_box.Text = ""
    cmd_box.PlaceholderText = "command here. try 'help'. enter empty command to re-run previous. use up/down arrow for history"
    cmd_box.Font = Enum.Font.Mono
    cmd_box.TextColor3 = Color3.new(1, 1, 1)
    cmd_box.TextXAlignment = Enum.TextXAlignment.Left
    cmd_box.TextSize = 14

    local hint_label = Instance.new("TextLabel")
    hint_label.Parent = cmd_box
    hint_label.Active = false
    hint_label.BackgroundTransparency = 1
    hint_label.Size = UDim2.fromScale(1, 1)
    hint_label.Position = UDim2.new()
    hint_label.RichText = true
    hint_label.Text = ""
    hint_label.Font = cmd_box.Font
    hint_label.TextColor3 = cmd_box.TextColor3
    local hint_label_text_transparency = 0.85
    hint_label.TextTransparency = hint_label_text_transparency
    hint_label.TextXAlignment = cmd_box.TextXAlignment
    hint_label.TextSize = cmd_box.TextSize

    local function showHint(hint)
        if hint then
            if hint_label.TextTransparency > hint_label_text_transparency then
                TweenService:Create(hint_label, tweeninfo1, {
                    TextTransparency = hint_label_text_transparency,
                }):Play()
            end

            hint_label.Text = hint

            local width = cmd_box.TextBounds.X + 4
            local size = UDim2.new(1, -width, 1, 0)
            local position = UDim2.fromOffset(width, 0)

            TweenService:Create(hint_label, tweeninfo1, {
                Size = size,
                Position = position,
            }):Play()
        else
            TweenService:Create(hint_label, tweeninfo1, {
                TextTransparency = 1,
            }):Play()
        end
    end

    local function getLocalHumanoid()
        local lchar = LocalPlayer.Character
        if not lchar then return nil end

        local lhum = lchar:FindFirstChildWhichIsA("Humanoid")
        if not lhum then return nil end

        return lhum
    end
    local function setHumanoidProperty(prop, value)
        local lhum = getLocalHumanoid()
        if not lhum then return end

        lhum[prop] = value
    end
    local function changeHumanoidState(state)
        local lhum = getLocalHumanoid()
        if not lhum then return end

        lhum:ChangeState(state)
    end

    local last_cmd
    local last_cmd_raw

    local help_text
    local command_list = {
        {help = {}},
        {undo = {}},
        {message = {
            aliases = { "msg" },
            hint = "[content...]",
        }},
        {goto = {
            aliases = { "tp", "teleport" },
            arg1 = "player",
        }},
        -- {kill = {
        --     aliases = { "die" },
        -- }},
        {walkspeed = {
            aliases = { "ws", "speed" },
            arg1 = "number",
        }},
        {jumppower = {
            aliases = { "jp" },
            arg1 = "number",
        }},
        {jump = {}},
        {sit = {
            undo = "unsit"
        }},
        {unsit = {}},
        {spectate = {
            aliases = { "spec" },
            arg1 = "player",
            undo = "unspectate"
        }},
        {unspectate = {
            aliases = { "unspec" },
        }}
    }
    local command_map = {}

    do
    local help_text_t = {"commands:"}

    for _, outer in command_list do
        local name, command = next(outer)
        command.name = name

        command_map[name] = command

        local help = name

        local aliases = command.aliases
        if aliases then
            for _, alias in aliases do
                command_map[alias] = command
                help = ("%s / %s"):format(help, alias)
            end
        else
            command.aliases = {}
        end

        local hint = command.hint
        local arg1_type = command.arg1

        if arg1_type then
            if not hint then
                hint = ("[%s]"):format(arg1_type)
                command.hint = hint
            end

            if arg1_type == "player" and command.arg1_can_be_localplayer == nil then
                command.arg1_can_be_localplayer = false
            end
        end

        if hint then
            help = ("%s %s"):format(help, hint)
        end

        table.insert(help_text_t, help)

        if not command.func then
            command.func = function(...)
                showMessage(("TODO: implement %s command (it had no.func)"):format(name))
            end
        end
    end

    help_text = table.concat(help_text_t, "\n  - ")
    end

    local runText

    local function getMatchingPlayers(str, can_be_localplayer)
        local list = {}

        local strlen = #str

        str = str:lower()
        for _, player in Players:GetPlayers() do
            local name = player.Name
            local namelower = name:lower()
            local pos = namelower:match("()" .. str)
            if pos and (if can_be_localplayer then true else player ~= LocalPlayer) then
                table.insert(list, {
                    player = player,
                    name = name,
                    namelen = #name,
                    namelower = namelower,
                    start = pos,
                    finish = pos + strlen
                })
            end
        end

        table.sort(list, function(a, b)
            return a.namelower < b.namelower
        end)
        -- TODO: sort again by score (closeness)
        return list
    end
    local function getMatchingCommands(str)
        local list = {}

        local strlen = #str
        if strlen < 1 then
            return list
        end

        str = str:lower()
        for name, command in command_map do
            local pos = name:match("()" .. str)
            if pos then
                table.insert(list, {
                    command = command,
                    name = name,
                    namelen = #name,
                    start = pos,
                    finish = pos + strlen
                })
            end
        end

        table.sort(list, function(a, b)
            return a.name < b.name
        end)
        -- TODO: sort again by score (closeness)
        return list
    end

    local function getTarget(str, can_be_localplayer)
        -- str = str:lower()
        -- for _, player in Players:GetPlayers() do
        --     local name = player.Name:lower()
        --     if name:match(str) and (if can_be_localplayer then true else player ~= LocalPlayer) then
        --         return player
        --     end
        -- end
        -- return nil
        local info = getMatchingPlayers(str, can_be_localplayer)[1]
        return if info then info.player else nil
    end

    local function getCommand(str)
        local info = getMatchingCommands(str)[1]
        return if info then info.command else nil
    end

    local function matchingListToNameList(list)
        local new = {}
        for k, v in list do
            new[k] = v.name
        end
        return new
    end

    command_map.help.func = function()
        showMessage(help_text)
    end
    command_map.undo.func = function()
        local last = last_cmd
        if not last then
            return
        end

        local new = last.undo
        if not new then
            return
        end

        runText(new)
    end
    command_map.message.func = function(...)
        showMessage(table.concat({...}, ' '))
    end
    command_map.goto.func = function(target)
        if not target then
            return
        end

        repeat
            local lchar = LocalPlayer.Character
            local tchar = target.Character

            if not lchar then break end
            if not tchar then break end

            local thrp = tchar:FindFirstChild("HumanoidRootPart")
            if not thrp then break end
            local tpos = thrp.Position

            lchar:MoveTo(tpos)
        until true
    end
    -- command_list.kill.func = function()
    --     setHumanoidProperty("Health", 0)
    -- end
    command_map.walkspeed.func = function(value)
        if not value then
            return
        end

        setHumanoidProperty("WalkSpeed", value)
    end
    command_map.jumppower.func = function(value)
        if not value then
            return
        end

        setHumanoidProperty("JumpPower", value)
    end
    command_map.jump.func = function()
        changeHumanoidState(Enum.HumanoidStateType.Jumping)
    end
    command_map.sit.func = function()
        changeHumanoidState(Enum.HumanoidStateType.Seated)
    end
    command_map.unsit.func = function()
        changeHumanoidState(Enum.HumanoidStateType.Running)
    end
    command_map.spectate.func = function(target)
        if not target then return end

        local camera = workspace.CurrentCamera

        spec_connection = RunService.Heartbeat:Connect(function()
            camera.CameraType = Enum.CameraType.Scriptable

            local tchar = target.Character
            if not tchar then return end

            local thrp = tchar:FindFirstChild("HumanoidRootPart")
            if not thrp then return end
            local tpos = thrp.Position

            camera.CFrame = CFrame.lookAt(tpos - Vector3.new(4, 0, 4), tpos)
        end)
    end
    command_map.unspectate.func = function()
        unspectate()
    end

    -- value is can_be_localplayer
    local arg1_is_target_map = {
        goto = false,
        tp = false,
        teleport = false,

        spec = false,
        spectate = false
    }

    function runText(text, dont_add_history)
        if dont_add_history == nil then
            dont_add_history = false
        end

        if #text < 1 then
            if last_cmd_raw and #last_cmd_raw > 0 then
                runText(last_cmd_raw, true)
            end
            return
        end

        local history_len = #history

        if history_pos <= history_len then
            local scratch = table.create(history_pos)
            table.move(history, 1, history_pos, 1, scratch)
            history = scratch
            history_len = history_pos
        elseif not dont_add_history then
            history_len += 1
            table.insert(history, text)
        end

        history_pos = history_len + 1

        local split = text:split(' ')

        local input_cmd = split[1]:lower()
        local split_len = #split
        local argc = split_len - 1
        local arg1 = split[2] or ""

        local command = getCommand(input_cmd)

        if command then
            local arguments = table.create(split_len)
            table.move(split, 2, split_len, 1, arguments)

            local arg1_type = command.arg1
            if arg1_type then
                local new_arg1

                if arg1_type == "player" then
                    new_arg1 = getTarget(arg1, command.arg1_can_be_localplayer)
                elseif arg1_type == "number" then
                    new_arg1 = tonumber(arg1)
                else
                    error(("unexpected arg1 type '%s'"):format(arg1_type))
                end

                arguments[1] = new_arg1
            end

            command.func(table.unpack(arguments, 1, argc))
        else
            showMessage(("Unknown command '%s'. Try 'help'"):format(input_cmd))
        end

        -- if cmd == "help" then
        --     showMessage(table.concat{
        --         "commands:\n",
        --         "  help\n",
        --         "  undo\n",
        --         "  msg / message [content...]\n",
        --         "  goto / tp / teleport [target]\n",
        --         -- "  kill / die\n",
        --         "  ws / walkspeed / speed [value]\n",
        --         "  jp / jumppower [value]\n",
        --         "  jump\n",
        --         "  sit\n",
        --         "  unsit\n",
        --         "  spec / spectate [target]\n",
        --         "  unspec / unspectate\n",
        --     })

        last_cmd = command
        last_cmd_raw = text
    end

    -- FIXME: we use TextBounds because the TextBounds isn't updated by the time the Text signal gets fired

    -- hint debugging
    -- cmd_box:GetPropertyChangedSignal("TextBounds"):Connect(function()
    --     local text = cmd_box.Text
    --     showHint(text)
    -- end)

    cmd_box:GetPropertyChangedSignal("TextBounds"):Connect(function()
        local hint

        local text = cmd_box.Text
        local split = text:split(' ')

        local cmd = split[1]:lower()
        local arg1 = split[2]

        local list

        if arg1 then
            arg1 = arg1 or ""

            local can_be_localplayer = arg1_is_target_map[cmd]
            if can_be_localplayer ~= nil then
                list = getMatchingPlayers(arg1, can_be_localplayer)
            else
                local command = getCommand(cmd)
                if command then
                    hint = command.hint
                end
            end
        else
            list = getMatchingCommands(cmd)
        end

        if list and next(list) then
            local names = matchingListToNameList(list)

            for k, v in list do
                local name = names[k]
                names[k] = ("%s<u>%s</u>%s"):format( name:sub(1, v.start - 1), name:sub(v.start, v.finish - 1), name:sub(v.finish, v.namelen) )
            end

            names[1] = ("<b>%s</b>"):format(names[1])

            hint = table.concat(names, ", ")
        end

        showHint(hint)
    end)

    cmd_box.FocusLost:Connect(function(enter)
        box_focused = false

        if enter then
            xpcall(runText, print, cmd_box.Text)
        end

        cmd_box.Text = ""
        cmdBoxFrameSetVisible(false)
    end)
    end

    gui.Parent = gui_parent

    local function setCmdBoxText(text)
        cmd_box.Text = text
        cmd_box.CursorPosition = #text + 1
    end

    table.insert(connection_list, UIS.InputBegan:Connect(function(input)
        if input.UserInputType ~= Enum.UserInputType.Keyboard then
            return
        end

        local keycode = input.KeyCode
        if keycode == Enum.KeyCode.Semicolon then
            cmdBoxFrameSetVisible(true)
            box_focused = true
            cmd_box:CaptureFocus()
        elseif keycode == Enum.KeyCode.Up then
            if box_focused then
                if history_pos > 1 then
                    history_pos -= 1
                end
                setCmdBoxText(history[history_pos] or "")
            end
        elseif keycode == Enum.KeyCode.Down then
            if box_focused then
                if history_pos < #history + 1 then
                    history_pos += 1
                end
                setCmdBoxText(history[history_pos])
            end
        end
    end))
end, function(err)
    print("err happened", err)
end)

