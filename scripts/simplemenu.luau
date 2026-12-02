local player = game.Players.LocalPlayer

xpcall(function()
    local gui = Instance.new("ScreenGui")
    gui.Name = "pwnedbyspiral"

    local frame = Instance.new("Frame")
    frame.Position = UDim2.new(0, 100, 0, 100)
    frame.Size = UDim2.new(0, 200, 0, 200)

    do
    local layout = Instance.new("UIListLayout")

    layout.Parent = frame
    end

    do
    local label = Instance.new("TextLabel")

    label.Size = UDim2.new(1, 0, 0, 20)
    label.Text = "Spiral"

    label.Parent = frame
    end

    local SPEED_OFF = 16
    local JUMPPOWER_OFF = 50

    local speed = SPEED_OFF
    local jumppower = JUMPPOWER_OFF

    do
    local button = Instance.new("TextButton")

    button.Text = ("Speed: off (%d)"):format(speed)

    local SPEED_ON = 32

    local enabled = false
    button.MouseButton1Click:Connect(function()
        enabled = not enabled

        speed = if enabled then SPEED_ON else SPEED_OFF

        button.Text = ("Speed: %s (%d)"):format(if enabled then "on" else "off", speed)

        local char = player.Character
        if not char then return end
        local humanoid = char:FindFirstChild("Humanoid")
        if not humanoid then return end

        humanoid.WalkSpeed = speed
    end)

    button.Parent = frame
    end
    do
    local button = Instance.new("TextButton")

    button.Text = ("JumpPower: off (%d)"):format(jumppower)

    local JUMPPOWER_ON = 80

    local enabled = false
    button.MouseButton1Click:Connect(function()
        enabled = not enabled

        jumppower = if enabled then JUMPPOWER_ON else JUMPPOWER_OFF

        button.Text = ("JumpPower: %s (%d)"):format(if enabled then "on" else "off", jumppower)

        local char = player.Character
        if not char then return end
        local humanoid = char:FindFirstChild("Humanoid")
        if not humanoid then return end

        humanoid.JumpPower = jumppower
    end)

    button.Parent = frame
    end

    player.CharacterAdded:Connect(function(char)
        local humanoid = char:WaitForChild("Humanoid")
        if speed ~= SPEED_OFF then
            humanoid.WalkSpeed = speed
        end
        if jumppower ~= JUMPPOWER_OFF then
            humanoid.JumpPower = jumppower
        end
    end)

    frame.Parent = gui
    gui.Parent = game.Players.LocalPlayer:FindFirstChild("PlayerGui")

    do
    local UIS = game:GetService('UserInputService')
    local dragToggle = nil
    local dragSpeed = 0.25
    local dragStart = nil
    local startPos = nil

    local function updateInput(input)
        local delta = input.Position - dragStart
        local position = UDim2.new(startPos.X.Scale, startPos.X.Offset + delta.X,
        startPos.Y.Scale, startPos.Y.Offset + delta.Y)
        game:GetService('TweenService'):Create(frame, TweenInfo.new(dragSpeed), {Position = position}):Play()
    end

    local hovered = false
    frame.MouseEnter:Connect(function()
        hovered = true
    end)
    frame.MouseLeave:Connect(function()
        hovered = false
    end)

    UIS.InputBegan:Connect(function(input)
        if not hovered then return end
        if input.UserInputType == Enum.UserInputType.MouseButton1 then 
            dragToggle = true
            dragStart = input.Position
            startPos = frame.Position
            -- input.Changed:Connect(function()
            --     if input.UserInputState == Enum.UserInputState.End then
            --         dragToggle = false
            --     end
            -- end)
        end
    end)
    UIS.InputEnded:Connect(function(input)
        if dragToggle and input.UserInputType == Enum.UserInputType.MouseButton1 then 
            dragToggle = false
        end
    end)
    UIS.InputChanged:Connect(function(input)
        if input.UserInputType == Enum.UserInputType.MouseMovement then
            if dragToggle then
                updateInput(input)
            end
        end
    end)
    end
end, function(err)
    print("err happened", err)
end)

