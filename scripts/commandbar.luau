local Players = game:GetService("Players")
local LocalPlayer = Players.LocalPlayer
local UIS = game:GetService("UserInputService")

xpcall(function()
    local gui = Instance.new("ScreenGui")
    gui.Name = "spiralcommandbar"
    gui.Enabled = false

    local frame = Instance.new("Frame")
    frame.Position = UDim2.new(0.5, -100, 1, -60)
    frame.Size = UDim2.new(0, 200, 0, 40)

    local box = Instance.new("TextBox")
    do
    box.BackgroundColor3 = Color3.new(0, 0, 0)
    box.Size = UDim2.new(1, -10, 1, -10)
    box.Position = UDim2.fromOffset(5, 5)
    box.Text = ""
    box.TextColor3 = Color3.new(1, 1, 1)
    box.PlaceholderText = "command here. try 'help'"
    box.TextXAlignment = Enum.TextXAlignment.Left

    local function getTarget(str, can_be_localplayer)
        str = str:lower()
        for _, player in Players:GetPlayers() do
            local name = player.Name:lower()
            if name:match(str) and (if can_be_localplayer then true else player ~= LocalPlayer) then
                return player
            end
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

    local last_cmd
    local last_entire_cmd
    local undo_map = {
        sit = "unsit",
        spec = "unspec",
        spectate = "unspectate"
    }
    local spec_connection

    local function runText(text)
        if #text < 1 then
            if last_entire_cmd and #last_entire_cmd > 0 then
                runText(last_entire_cmd)
                return
            end
        end

        local split = text:split(' ')

        local cmd = split[1]:lower()
        local arg1 = split[2]

        if cmd == "help" then
            print(table.concat{
                "commands:\n",
                "  help\n",
                "  undo\n",
                "  goto / tp / teleport\n",
                "  ws / walkspeed / speed\n",
                "  jp / jumppower\n",
                "  jump\n",
                "  sit\n",
                "  unsit\n",
                "  spec / spectate\n",
                "  unspec / unspectate"
            })
        elseif cmd == "goto" or cmd == "tp" or cmd == "teleport" then
            local target = getTarget(arg1, false)
            if target then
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
        elseif cmd == "ws" or cmd == "walkspeed" or cmd == "speed" then
            local amount = tonumber(arg1)
            if amount then
                setHumanoidProperty("WalkSpeed", amount)
            end
        elseif cmd == "jp" or cmd == "jumppower" then
            local amount = tonumber(arg1)
            if amount then
                setHumanoidProperty("JumpPower", amount)
            end
        elseif cmd == "jump" then
            local lhum = getLocalHumanoid()
            if lhum then
                lhum:ChangeState(Enum.HumanoidStateType.Jumping)
            end
        elseif cmd == "sit" then
            local lhum = getLocalHumanoid()
            if lhum then
                lhum:ChangeState(Enum.HumanoidStateType.Seated)
            end
        elseif cmd == "unsit" then
            local lhum = getLocalHumanoid()
            if lhum then
                lhum:ChangeState(Enum.HumanoidStateType.Running)
            end
        elseif cmd == "spec" or cmd == "spectate" then
            local target = getTarget(arg1, false)
            if target then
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
        elseif cmd == "unspec" or cmd == "unspectate" then
            if spec_connection then
                spec_connection:Disconnect()
                spec_connection = nil

                local camera = workspace.CurrentCamera

                camera.CameraType = Enum.CameraType.Custom
            end
        elseif cmd == "undo" then
            local newcmd = undo_map[last_cmd]
            if newcmd then
                runText(newcmd)
            end
        end

        last_cmd = cmd
        last_entire_cmd = text
    end

    box.FocusLost:Connect(function(enter)
        if enter then
            local text = box.Text
            runText(box.Text)
        end

        box.Text = ""
        gui.Enabled = false
    end)

    box.Parent = frame
    end

    frame.Parent = gui
    gui.Parent = LocalPlayer:FindFirstChild("PlayerGui")

    UIS.InputBegan:Connect(function(input)
        if input.UserInputType ~= Enum.UserInputType.Keyboard then
            return
        end
        if input.KeyCode ~= Enum.KeyCode.Semicolon then
            return
        end

        gui.Enabled = true
        box:CaptureFocus()
    end)
end, function(err)
    print("err happened", err)
end)

