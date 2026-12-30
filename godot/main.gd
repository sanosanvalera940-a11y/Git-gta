extends Node3D

const VirtualStick = preload("res://virtual_stick.gd")
const WALK_SPEED := 4.0
const RUN_SPEED := 6.8
const GRAVITY := 22.0

var stage := 0
var qte_count := 0
var player: CharacterBody3D
var camera_pivot: Node3D
var camera: Camera3D
var level_root: Node3D
var goal: Vector3
var move_touch := Vector2.ZERO
var look_touch_id := -1
var last_look := Vector2.ZERO
var look_delta := Vector2.ZERO
var aiming := false
var running := false
var mission_label: Label
var hint_label: Label
var stick: Control
var police: Node3D
var police_active := false
var ending_triggered := false
var in_vehicle := false
var accelerate_touch := false
var car: CharacterBody3D
var collect_button: Button
var walk_phase := 0.0
var radar_player: ColorRect
var radar_goal: ColorRect
var radar_label: Label
var cutscene_active := false
var cutscene_layer: CanvasLayer
var cutscene_subtitle: Label
var cutscene_title: Label
var cutscene_lucia: Node3D
var cutscene_generation := 0
var cutscene_is_opening := false
var saved_cinematic_camera_position := Vector3.ZERO
var saved_cinematic_camera_rotation := Vector3.ZERO
var saved_cinematic_pivot_rotation := Vector3.ZERO
var saved_cinematic_fov := 70.0
var objective_text := [
	"Поговори хотя бы с одной сокамерницей.",
	"Следуй за CO Wilson к кабинету консультанта.",
	"Наведи L2 на кассира и нажми □, чтобы потребовать деньги.",
	"Забери деньги со стойки кнопкой △.",
	"Сбрось захват: нажми □ три раза.",
	"Уйди от полиции через переулок пешком или сядь в машину кнопкой △ и доберись до выхода.",
	"Вернись к кофейне. При приближении срабатывает сюжетный арест.",
	"ПРОЛОГ ЗАВЕРШЁН",
	"Доберись до убежища на машине или пешком. Не дай полиции догнать тебя.",
	"ГЛАВА 2 ЗАВЕРШЕНА  /  VICE CITY"
]
var stage_title := [
	"HAMLET CORRECTIONAL  /  КАМЕРА",
	"HAMLET CORRECTIONAL  /  КОРИДОР",
	"PAYDAY LOANS  /  ОГРАБЛЕНИЕ",
	"PAYDAY LOANS  /  ЗАБРАТЬ ДЕНЬГИ",
	"PAYDAY LOANS  /  QTE",
	"VICE CITY  /  ПОГОНЯ В ПЕРЕУЛКЕ",
	"VICE CITY  /  ВОЗВРАЩЕНИЕ К КОФЕЙНЕ",
	"МИССИЯ ЗАВЕРШЕНА",
	"VICE CITY  /  NEON RUN — ПОГОНЯ ДО УБЕЖИЩА",
	"NEON RUN  /  ГЛАВА ЗАВЕРШЕНА"
]

func _ready() -> void:
	_setup_world_visuals()
	_setup_input_map()
	_create_player()
	_create_hud()
	_build_stage()
	_update_hud()
	# Wait until the first frame is actually presented before starting the
	# opening cinematic. This avoids racing Android's initial Surface setup.
	await get_tree().process_frame
	await _play_prologue_cutscene()

func _process(delta: float) -> void:
	if player == null:
		return
	_update_minimap()
	if cutscene_active:
		return
	if Input.is_action_just_pressed("interact"):
		if stage == 5 or stage == 6 or stage == 7:
			if in_vehicle:
				_exit_vehicle()
			else:
				_jump()
		else:
			_interact()
	if Input.is_action_just_pressed("jump"):
		_jump()

	if in_vehicle:
		_drive_vehicle(delta)
	else:
		_move_player(delta)

	var look_axis := Input.get_vector("look_left", "look_right", "look_up", "look_down")
	camera_pivot.rotation.y -= look_axis.x * delta * 2.4
	camera_pivot.rotation.x = clamp(camera_pivot.rotation.x - look_axis.y * delta * 1.8, -0.75, 0.18)
	if look_delta.length() > 0.0:
		camera_pivot.rotation.y -= look_delta.x * 0.006
		camera_pivot.rotation.x = clamp(camera_pivot.rotation.x - look_delta.y * 0.006, -0.75, 0.18)
		look_delta = Vector2.ZERO

	if stage == 5 and not ending_triggered and _near_goal():
		ending_triggered = true
		_return_to_counselor()
	if stage == 6 and not ending_triggered and _near_goal():
		ending_triggered = true
		_finish_prologue()
	if stage == 7 and not ending_triggered and _near_goal():
		ending_triggered = true
		_finish_second_mission()
	if police_active and is_instance_valid(police) and (stage == 5 or stage == 7):
		var to_player: Vector3 = player.global_position - police.global_position
		to_player.y = 0.0
		if to_player.length() > 1.2:
			police.global_position += to_player.normalized() * delta * 2.25
			police.look_at(Vector3(player.global_position.x, police.global_position.y, player.global_position.z), Vector3.UP)


func _play_prologue_cutscene() -> void:
	# A visible, self-contained in-engine prologue scene. The character is a
	# procedural placeholder, not a ripped or official Rockstar asset.
	cutscene_generation += 1
	var my_generation := cutscene_generation
	cutscene_is_opening = true
	cutscene_active = true
	mission_label.visible = false
	hint_label.visible = false
	stick.visible = false
	move_touch = Vector2.ZERO
	player.velocity = Vector3.ZERO

	# Wait one rendered frame so the Android Surface/Viewport and camera exist.
	await get_tree().process_frame
	if not is_instance_valid(camera) or not is_instance_valid(level_root):
		push_warning("Cutscene fallback: camera or level root is unavailable.")
		_finish_cutscene_fallback()
		return
	camera.make_current()
	player.global_position = Vector3(0.0, 0.0, 7.0)
	player.rotation = Vector3.ZERO
	camera_pivot.position = Vector3(0.0, 1.45, 0.0)
	camera_pivot.rotation = Vector3(-0.13, 0.0, 0.0)
	camera.position = Vector3(0.0, 1.75, 5.2)
	camera.fov = 52.0
	camera.current = true

	cutscene_lucia = _create_cutscene_lucia(Vector3(0.0, 0.0, -1.8))
	var lucia := cutscene_lucia
	level_root.add_child(lucia)
	var guard := _make_npc("CO_Wilson_Cutscene", Vector3(-3.2, 0.0, -4.8), Color(0.16, 0.23, 0.34))
	level_root.add_child(guard)
	guard.rotation.y = 0.35

	cutscene_layer = CanvasLayer.new()
	cutscene_layer.layer = 20
	add_child(cutscene_layer)

	# Never cover the rendered 3D scene with an opaque full-screen black frame.
	var shade := ColorRect.new()
	shade.color = Color(0.0, 0.0, 0.0, 0.52)
	shade.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	shade.mouse_filter = Control.MOUSE_FILTER_IGNORE
	cutscene_layer.add_child(shade)

	var top_bar := ColorRect.new()
	top_bar.color = Color(0.0, 0.0, 0.0, 0.82)
	top_bar.anchor_right = 1.0
	top_bar.offset_bottom = 58.0
	top_bar.mouse_filter = Control.MOUSE_FILTER_IGNORE
	cutscene_layer.add_child(top_bar)

	var bottom_bar := ColorRect.new()
	bottom_bar.color = Color(0.0, 0.0, 0.0, 0.82)
	bottom_bar.anchor_top = 1.0
	bottom_bar.anchor_right = 1.0
	bottom_bar.offset_top = -112.0
	bottom_bar.mouse_filter = Control.MOUSE_FILTER_IGNORE
	cutscene_layer.add_child(bottom_bar)

	cutscene_title = Label.new()
	cutscene_title.text = "VODKA PORT 0.1  /  PROLOGUE"
	cutscene_title.position = Vector2(30, 17)
	cutscene_title.add_theme_font_size_override("font_size", 19)
	cutscene_title.add_theme_color_override("font_color", Color(0.98, 0.48, 0.68))
	cutscene_layer.add_child(cutscene_title)

	cutscene_subtitle = Label.new()
	cutscene_subtitle.anchor_left = 0.08
	cutscene_subtitle.anchor_right = 0.88
	cutscene_subtitle.anchor_top = 1.0
	cutscene_subtitle.offset_top = -88.0
	cutscene_subtitle.offset_bottom = -24.0
	cutscene_subtitle.add_theme_font_size_override("font_size", 21)
	cutscene_subtitle.add_theme_color_override("font_color", Color.WHITE)
	cutscene_subtitle.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	cutscene_layer.add_child(cutscene_subtitle)
	_add_cutscene_skip_button()

	var fade_in := create_tween()
	fade_in.tween_property(shade, "color:a", 0.12, 0.75)
	cutscene_title.text = "HAMLET CORRECTIONAL  /  07:15 AM"
	cutscene_subtitle.text = "Тюремная камера. Люсия молча смотрит на утренний свет за решёткой."
	await get_tree().create_timer(2.8).timeout
	if my_generation != cutscene_generation:
		return
	if not _cutscene_is_valid():
		return

	cutscene_title.text = "LUCIA  /  HAMLET PRISON"
	cutscene_subtitle.text = "Люсия: «Сколько ещё дней я должна здесь провести?»"
	var head: Node3D = lucia.get_node("HeadPivot")
	var arm: Node3D = lucia.get_node("Arm_R")
	var first_motion := create_tween()
	first_motion.tween_property(head, "rotation:x", -0.12, 0.8)
	first_motion.parallel().tween_property(arm, "rotation:z", -0.75, 0.8)
	first_motion.parallel().tween_property(lucia, "rotation:y", 0.12, 1.0)
	var shot_one := create_tween()
	shot_one.tween_property(camera, "position", Vector3(-1.7, 1.45, 4.2), 2.5)
	shot_one.parallel().tween_property(camera_pivot, "rotation:y", -0.22, 2.5)
	await get_tree().create_timer(3.0).timeout
	if my_generation != cutscene_generation:
		return
	if not _cutscene_is_valid():
		return

	cutscene_subtitle.text = "CO WILSON: «Люсия. На выход. Тебя ждёт консультант.»"
	var guard_move := create_tween()
	guard_move.tween_property(guard, "position:z", -3.8, 1.1)
	var shot_two := create_tween()
	shot_two.tween_property(camera, "position", Vector3(2.0, 1.55, 4.4), 2.2)
	shot_two.parallel().tween_property(camera_pivot, "rotation:y", 0.24, 2.2)
	await get_tree().create_timer(2.8).timeout
	if my_generation != cutscene_generation:
		return
	if not _cutscene_is_valid():
		return

	cutscene_subtitle.text = "Люсия поднимается с койки. За дверью начинается следующий этап её истории."
	var stand := create_tween()
	stand.tween_property(lucia, "position:y", 0.08, 0.65)
	stand.parallel().tween_property(head, "rotation:x", 0.0, 0.65)
	stand.parallel().tween_property(arm, "rotation:z", 0.0, 0.65)
	var close_shot := create_tween()
	close_shot.tween_property(camera, "position", Vector3(0.0, 1.35, 3.5), 1.8)
	close_shot.parallel().tween_property(camera_pivot, "rotation", Vector3(-0.1, 0.0, 0.0), 1.8)
	await get_tree().create_timer(2.6).timeout
	if my_generation != cutscene_generation:
		return
	if not _cutscene_is_valid():
		return

	cutscene_subtitle.text = "ПРОЛОГ  /  ГЛАВА 1"
	cutscene_title.text = "LUCIA"
	await get_tree().create_timer(1.2).timeout
	if my_generation != cutscene_generation:
		return
	_finish_cutscene_fallback()


func _play_mission_intro_cutscene() -> void:
	if stage <= 0 or stage >= stage_title.size() or not is_instance_valid(player) or not is_instance_valid(camera):
		return
	cutscene_generation += 1
	var my_generation := cutscene_generation
	cutscene_is_opening = false
	cutscene_active = true
	move_touch = Vector2.ZERO
	look_delta = Vector2.ZERO
	player.velocity = Vector3.ZERO
	mission_label.visible = false
	hint_label.visible = false
	stick.visible = false

	# Explicitly make the game camera current before drawing the cinematic layer.
	camera.make_current()
	camera.current = true
	saved_cinematic_camera_position = camera.position
	saved_cinematic_camera_rotation = camera.rotation
	saved_cinematic_pivot_rotation = camera_pivot.rotation
	saved_cinematic_fov = camera.fov
	camera.position = Vector3(0.0, 1.35, 3.65)
	camera.rotation = Vector3(-0.16, 0.0, 0.0)
	camera.fov = 48.0

	cutscene_layer = CanvasLayer.new()
	cutscene_layer.layer = 30
	add_child(cutscene_layer)
	var shade := ColorRect.new()
	shade.color = Color(0.0, 0.0, 0.0, 0.38)
	shade.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	shade.mouse_filter = Control.MOUSE_FILTER_IGNORE
	cutscene_layer.add_child(shade)
	var top_bar := ColorRect.new()
	top_bar.color = Color(0.0, 0.0, 0.0, 0.82)
	top_bar.anchor_right = 1.0
	top_bar.offset_bottom = 54.0
	top_bar.mouse_filter = Control.MOUSE_FILTER_IGNORE
	cutscene_layer.add_child(top_bar)
	var bottom_bar := ColorRect.new()
	bottom_bar.color = Color(0.0, 0.0, 0.0, 0.82)
	bottom_bar.anchor_top = 1.0
	bottom_bar.anchor_right = 1.0
	bottom_bar.offset_top = -108.0
	bottom_bar.mouse_filter = Control.MOUSE_FILTER_IGNORE
	cutscene_layer.add_child(bottom_bar)

	cutscene_title = Label.new()
	cutscene_title.position = Vector2(28.0, 15.0)
	cutscene_title.add_theme_font_size_override("font_size", 19)
	cutscene_title.add_theme_color_override("font_color", Color(0.98, 0.48, 0.68))
	cutscene_layer.add_child(cutscene_title)
	cutscene_subtitle = Label.new()
	cutscene_subtitle.anchor_left = 0.07
	cutscene_subtitle.anchor_right = 0.92
	cutscene_subtitle.anchor_top = 1.0
	cutscene_subtitle.offset_top = -86.0
	cutscene_subtitle.offset_bottom = -22.0
	cutscene_subtitle.add_theme_font_size_override("font_size", 20)
	cutscene_subtitle.add_theme_color_override("font_color", Color.WHITE)
	cutscene_subtitle.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	cutscene_layer.add_child(cutscene_subtitle)
	_add_cutscene_skip_button()

	var titles := [
		"",
		"HAMLET CORRECTIONAL  /  PRISON CORRIDOR",
		"VICE CITY  /  PAYDAY LOANS",
		"PAYDAY LOANS  /  THE TAKE",
		"PAYDAY LOANS  /  STRUGGLE",
		"VICE CITY  /  THE GETAWAY",
		"VICE CITY  /  COFFEE SHOP",
		"PROLOGUE  /  CONSEQUENCES",
		"VICE CITY  /  NEON RUN",
		"NEON RUN  /  SAFEHOUSE"
	]
	var lines := [
		"",
		"CO WILSON ведёт Люсию по тюремному коридору. Впереди — кабинет консультанта.",
		"Позже. Люсия и её напарник входят в MoneyShift. План ограбления начинается.",
		"Кассир отступает за стойку. Люсия требует деньги.",
		"Ситуация выходит из-под контроля. Начинается борьба за свободу.",
		"Снаружи уже слышны сирены. Люсия должна выбраться из переулка.",
		"У кофейни всё выглядит спокойно, но это затишье перед развязкой.",
		"Последствия ограбления настигли Люсию. История продолжается.",
		"Сирены приближаются. Доберись до убежища через ночной город.",
		"Ты скрылся. Следующая глава истории будет доступна в будущем обновлении."
	]
	cutscene_title.text = titles[stage]
	cutscene_subtitle.text = lines[stage]
	var fade := create_tween()
	fade.tween_property(shade, "color:a", 0.14, 0.55)
	var move_camera := create_tween()
	move_camera.tween_property(camera, "position", Vector3(0.9, 1.55, 3.1), 1.15)
	move_camera.parallel().tween_property(camera, "fov", 43.0, 1.15)
	await get_tree().create_timer(2.65).timeout
	if my_generation != cutscene_generation:
		return
	_finish_mission_cutscene()


func _add_cutscene_skip_button() -> void:
	var skip_button := Button.new()
	skip_button.text = "ПРОПУСТИТЬ  ›"
	skip_button.anchor_left = 1.0
	skip_button.anchor_right = 1.0
	skip_button.offset_left = -205.0
	skip_button.offset_right = -18.0
	skip_button.offset_top = 14.0
	skip_button.offset_bottom = 58.0
	skip_button.focus_mode = Control.FOCUS_NONE
	skip_button.add_theme_font_size_override("font_size", 17)
	skip_button.pressed.connect(_skip_active_cutscene)
	cutscene_layer.add_child(skip_button)


func _skip_active_cutscene() -> void:
	if not cutscene_active:
		return
	# Invalidate every suspended cinematic coroutine before cleaning up its UI.
	cutscene_generation += 1
	if cutscene_is_opening:
		_finish_cutscene_fallback()
	else:
		_finish_mission_cutscene()


func _finish_mission_cutscene() -> void:
	if is_instance_valid(cutscene_layer):
		cutscene_layer.queue_free()
	if is_instance_valid(camera):
		camera.position = saved_cinematic_camera_position
		camera.rotation = saved_cinematic_camera_rotation
		camera_pivot.rotation = saved_cinematic_pivot_rotation
		camera.fov = saved_cinematic_fov
		camera.make_current()
	cutscene_active = false
	if is_instance_valid(mission_label):
		mission_label.visible = true
	if is_instance_valid(hint_label):
		hint_label.visible = true
	if is_instance_valid(stick):
		stick.visible = true
	if stage >= 0 and stage < objective_text.size():
		_show_hint(objective_text[stage])


func _create_cutscene_lucia(at: Vector3) -> Node3D:
	var actor := Node3D.new()
	actor.name = "Lucia_Cinematic_Character"
	actor.position = at
	actor.rotation.y = PI
	actor.set_meta("character_type", "procedural_placeholder")

	var body := MeshInstance3D.new()
	body.name = "Torso"
	var torso_mesh := CapsuleMesh.new()
	torso_mesh.radius = 0.29
	torso_mesh.height = 1.12
	body.mesh = torso_mesh
	body.position.y = 1.05
	body.material_override = _material(Color(0.68, 0.31, 0.39))
	actor.add_child(body)

	var hips := MeshInstance3D.new()
	var hips_mesh := SphereMesh.new()
	hips_mesh.radius = 0.31
	hips_mesh.height = 0.38
	hips.mesh = hips_mesh
	hips.position.y = 0.58
	hips.scale = Vector3(1.0, 0.7, 0.72)
	hips.material_override = _material(Color(0.48, 0.25, 0.3))
	actor.add_child(hips)

	var legs := MeshInstance3D.new()
	var legs_mesh := CapsuleMesh.new()
	legs_mesh.radius = 0.13
	legs_mesh.height = 0.86
	legs.mesh = legs_mesh
	legs.position = Vector3(-0.16, 0.25, 0.0)
	legs.material_override = _material(Color(0.22, 0.24, 0.27))
	actor.add_child(legs)
	var leg_right := legs.duplicate() as MeshInstance3D
	leg_right.position.x = 0.16
	actor.add_child(leg_right)

	var head_pivot := Node3D.new()
	head_pivot.name = "HeadPivot"
	head_pivot.position.y = 1.78
	actor.add_child(head_pivot)
	var head := MeshInstance3D.new()
	head.name = "Face"
	var head_mesh := SphereMesh.new()
	head_mesh.radius = 0.225
	head_mesh.height = 0.45
	head.mesh = head_mesh
	head.scale = Vector3(0.88, 1.0, 0.92)
	head.material_override = _material(Color(0.72, 0.49, 0.38))
	head_pivot.add_child(head)

	var hair := MeshInstance3D.new()
	var hair_mesh := SphereMesh.new()
	hair_mesh.radius = 0.245
	hair_mesh.height = 0.5
	hair.mesh = hair_mesh
	hair.position = Vector3(0.0, 0.075, 0.075)
	hair.scale = Vector3(1.08, 1.0, 1.08)
	hair.material_override = _material(Color(0.12, 0.075, 0.055))
	head_pivot.add_child(hair)
	var hair_back := MeshInstance3D.new()
	var hair_back_mesh := SphereMesh.new()
	hair_back_mesh.radius = 0.19
	hair_back_mesh.height = 0.55
	hair_back.mesh = hair_back_mesh
	hair_back.position = Vector3(0.0, -0.19, 0.13)
	hair_back.scale = Vector3(1.15, 1.35, 0.9)
	hair_back.material_override = _material(Color(0.1, 0.06, 0.045))
	head_pivot.add_child(hair_back)

	for eye_x in [-0.075, 0.075]:
		var eye := MeshInstance3D.new()
		var eye_mesh := SphereMesh.new()
		eye_mesh.radius = 0.025
		eye_mesh.height = 0.05
		eye.mesh = eye_mesh
		eye.position = Vector3(eye_x, 0.015, -0.196)
		eye.material_override = _material(Color(0.055, 0.045, 0.04))
		head_pivot.add_child(eye)

	var arm_left := _create_lucia_arm("Arm_L", Vector3(-0.39, 1.43, 0.0), -0.42)
	actor.add_child(arm_left)
	var arm_right := _create_lucia_arm("Arm_R", Vector3(0.39, 1.43, 0.0), 0.42)
	actor.add_child(arm_right)
	return actor


func _create_lucia_arm(label: String, at: Vector3, angle: float) -> Node3D:
	var pivot := Node3D.new()
	pivot.name = label
	pivot.position = at
	pivot.rotation.z = angle
	var sleeve := MeshInstance3D.new()
	var sleeve_mesh := CapsuleMesh.new()
	sleeve_mesh.radius = 0.115
	sleeve_mesh.height = 0.78
	sleeve.mesh = sleeve_mesh
	sleeve.position.y = -0.31
	sleeve.material_override = _material(Color(0.64, 0.29, 0.36))
	pivot.add_child(sleeve)
	var hand := MeshInstance3D.new()
	var hand_mesh := SphereMesh.new()
	hand_mesh.radius = 0.105
	hand_mesh.height = 0.21
	hand.mesh = hand_mesh
	hand.position.y = -0.69
	hand.material_override = _material(Color(0.72, 0.49, 0.38))
	pivot.add_child(hand)
	return pivot


func _cutscene_is_valid() -> bool:
	return is_instance_valid(cutscene_layer) and is_instance_valid(camera) and is_instance_valid(player)


func _finish_cutscene_fallback() -> void:
	if is_instance_valid(cutscene_layer):
		cutscene_layer.queue_free()
	if is_instance_valid(camera):
		camera.current = true
		camera.position = Vector3(0.0, 2.25, 5.2)
		camera_pivot.position = Vector3(0.0, 1.45, 0.0)
		camera_pivot.rotation = Vector3(-0.2, 0.0, 0.0)
	if is_instance_valid(player):
		player.position = Vector3(-4.0, 0.1, 5.0)
		player.velocity = Vector3.ZERO
	cutscene_active = false
	if is_instance_valid(mission_label):
		mission_label.visible = true
	if is_instance_valid(hint_label):
		hint_label.visible = true
	if is_instance_valid(stick):
		stick.visible = true
	if is_instance_valid(cutscene_lucia):
		cutscene_lucia.queue_free()
	_show_hint("Кат-сцена завершена. Подойди к сокамернице и нажми × / ВЗАИМОДЕЙСТВИЕ.")



func _setup_world_environment() -> void:
	# Explicit lighting is mandatory on Android's Mobile renderer. Without a
	# WorldEnvironment and lights the procedural StandardMaterial surfaces look black.
	var world := WorldEnvironment.new()
	world.name = "LeonidaWorldEnvironment"
	var environment := Environment.new()
	environment.background_mode = Environment.BG_SKY
	var sky := Sky.new()
	var sky_material := ProceduralSkyMaterial.new()
	sky_material.sky_top_color = Color(0.055, 0.12, 0.22)
	sky_material.sky_horizon_color = Color(0.78, 0.56, 0.39)
	sky_material.ground_bottom_color = Color(0.035, 0.045, 0.065)
	sky_material.ground_horizon_color = Color(0.22, 0.18, 0.16)
	sky.sky_material = sky_material
	environment.sky = sky
	environment.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	environment.ambient_light_color = Color(0.62, 0.68, 0.78)
	environment.ambient_light_energy = 0.85
	environment.ambient_light_sky_contribution = 0.0
	environment.tonemap_mode = Environment.TONE_MAPPER_FILMIC
	environment.tonemap_exposure = 1.15
	environment.reflected_light_source = Environment.REFLECTION_SOURCE_BG
	world.environment = environment
	add_child(world)
	var sun := DirectionalLight3D.new()
	sun.name = "Warm_South_Florida_Sun"
	sun.rotation_degrees = Vector3(-48.0, -28.0, 0.0)
	sun.light_color = Color(1.0, 0.78, 0.62)
	sun.light_energy = 1.35
	sun.shadow_enabled = true
	add_child(sun)
	var fill := OmniLight3D.new()
	fill.name = "Soft_Camera_Fill"
	fill.position = Vector3(0, 8, 3)
	fill.light_color = Color(0.58, 0.72, 1.0)
	fill.light_energy = 1.0
	fill.omni_range = 30.0
	add_child(fill)

func _add_area_light(label: String, position: Vector3, color: Color, energy: float = 1.2) -> void:
	var light := OmniLight3D.new()
	light.name = label
	light.position = position
	light.light_color = color
	light.light_energy = energy
	light.omni_range = 10.0
	light.shadow_enabled = false
	level_root.add_child(light)

func _add_detail_box(label: String, position: Vector3, size: Vector3, color: Color) -> void:
	_add_box(label, position, size, color)

func _add_prison_details() -> void:
	# Hamlet Correctional: institutional teal paint, barred glass, bunks,
	# steel furniture, fluorescent fixtures and a common-room sightline.
	_add_box("Prison_Back_Teal", Vector3(0, 2.2, -13.55), Vector3(27, 4.4, 0.25), Color(0.22, 0.34, 0.34))
	_add_box("Prison_Left_Teal", Vector3(-13.55, 2.2, 0), Vector3(0.25, 4.4, 27), Color(0.25, 0.36, 0.35))
	_add_box("Prison_Right_Teal", Vector3(13.55, 2.2, 0), Vector3(0.25, 4.4, 27), Color(0.25, 0.36, 0.35))
	_add_box("Cell_Window_Glass", Vector3(-4, 2.55, -13.36), Vector3(4.0, 1.5, 0.08), Color(0.19, 0.34, 0.39))
	_add_box("Window_Mullion", Vector3(-4, 2.55, -13.28), Vector3(0.08, 1.55, 0.12), Color(0.62, 0.66, 0.63))
	_add_box("Bunk_Mattress_A", Vector3(-4, 1.05, -3), Vector3(2.9, 0.22, 1.0), Color(0.55, 0.59, 0.57))
	_add_box("Bunk_Frame_A", Vector3(-4, 0.62, -3), Vector3(3.05, 0.12, 1.1), Color(0.13, 0.17, 0.19))
	_add_box("Bunk_Mattress_B", Vector3(4, 1.05, 3), Vector3(2.9, 0.22, 1.0), Color(0.49, 0.54, 0.52))
	_add_box("Cell_Table", Vector3(4, 0.92, -2), Vector3(1.7, 0.12, 1.3), Color(0.28, 0.23, 0.19))
	_add_box("Cell_Table_Leg1", Vector3(3.35, 0.45, -2.45), Vector3(0.1, 0.9, 0.1), Color(0.16, 0.18, 0.18))
	_add_box("Cell_Table_Leg2", Vector3(4.65, 0.45, -2.45), Vector3(0.1, 0.9, 0.1), Color(0.16, 0.18, 0.18))
	_add_box("Cell_Locker", Vector3(-7.0, 1.2, 1.5), Vector3(1.1, 2.4, 0.8), Color(0.19, 0.27, 0.29))
	_add_box("Ceiling_Fluorescent", Vector3(0, 3.72, 0), Vector3(4.5, 0.08, 0.35), Color(0.83, 0.88, 0.78))
	_add_area_light("Prison_Fluorescent_Light", Vector3(0, 3.35, 0), Color(0.72, 0.86, 0.82), 1.45)

func _add_corridor_details() -> void:
	_add_box("Corridor_Floor_Inlay", Vector3(0, 0.015, 0), Vector3(5.5, 0.025, 25), Color(0.29, 0.34, 0.34))
	for z in [-9.0, -3.0, 3.0, 9.0]:
		_add_box("Corridor_Light_" + str(z), Vector3(0, 3.75, z), Vector3(3.2, 0.08, 0.35), Color(0.82, 0.86, 0.76))
		_add_area_light("Corridor_Lamp_" + str(z), Vector3(0, 3.35, z), Color(0.75, 0.86, 0.82), 0.9)
	_add_box("Office_Glass", Vector3(0, 2.0, -11.7), Vector3(5.5, 2.0, 0.08), Color(0.23, 0.39, 0.42))
	_add_box("Office_Desk", Vector3(0, 0.85, -9.0), Vector3(4.0, 0.18, 1.3), Color(0.33, 0.24, 0.19))
	_add_box("Office_Chair", Vector3(-2.2, 0.55, -9.0), Vector3(0.8, 1.1, 0.8), Color(0.17, 0.21, 0.22))
	_add_area_light("Counselor_Office_Light", Vector3(0, 3.0, -9.0), Color(1.0, 0.82, 0.65), 1.1)

func _add_moneyshift_details() -> void:
	# Payday Loans / MoneyShift: narrow retail interior, glass teller barrier,
	# service counter, branded color accents, fluorescent panels and street frontage.
	_add_box("MoneyShift_BackWall", Vector3(0, 2.2, -13.5), Vector3(27, 4.4, 0.3), Color(0.22, 0.27, 0.29))
	_add_box("MoneyShift_Sign", Vector3(0, 3.35, -13.28), Vector3(7.5, 0.8, 0.12), Color(0.13, 0.48, 0.43))
	_add_box("MoneyShift_Sign_LetterBand", Vector3(0, 3.35, -13.18), Vector3(6.7, 0.12, 0.06), Color(0.94, 0.72, 0.34))
	_add_box("Teller_Glass", Vector3(0, 2.15, -7.65), Vector3(8.8, 1.55, 0.08), Color(0.24, 0.43, 0.48))
	_add_box("Teller_Glass_Frame", Vector3(0, 2.15, -7.58), Vector3(9.0, 0.09, 0.12), Color(0.62, 0.66, 0.63))
	_add_box("Counter_Top", Vector3(0, 1.38, -5.0), Vector3(10.2, 0.16, 1.35), Color(0.18, 0.22, 0.22))
	_add_box("Counter_Front", Vector3(0, 0.67, -4.55), Vector3(10.0, 1.25, 0.22), Color(0.36, 0.25, 0.18))
	_add_box("Queue_Railing_Left", Vector3(-5.4, 0.55, 0), Vector3(0.12, 1.1, 5.0), Color(0.64, 0.52, 0.33))
	_add_box("Queue_Railing_Right", Vector3(5.4, 0.55, 0), Vector3(0.12, 1.1, 5.0), Color(0.64, 0.52, 0.33))
	_add_box("Retail_Floor_Rug", Vector3(0, 0.025, 2), Vector3(7.5, 0.03, 4.0), Color(0.29, 0.27, 0.24))
	for x in [-4.5, 0.0, 4.5]:
		_add_box("Retail_Ceiling_Panel_" + str(x), Vector3(x, 3.75, 0), Vector3(2.8, 0.08, 1.0), Color(0.86, 0.88, 0.8))
		_add_area_light("Retail_Light_" + str(x), Vector3(x, 3.3, 0), Color(1.0, 0.88, 0.72), 1.0)
	_add_box("Window_Left", Vector3(-10, 2.0, 13.55), Vector3(4.0, 1.5, 0.08), Color(0.18, 0.37, 0.42))
	_add_box("Window_Right", Vector3(10, 2.0, 13.55), Vector3(4.0, 1.5, 0.08), Color(0.18, 0.37, 0.42))

func _add_alley_details() -> void:
	# Narrow service lane behind pastel South Florida storefronts.
	_add_box("Alley_Asphalt", Vector3(0, -0.02, 0), Vector3(13.5, 0.04, 25), Color(0.12, 0.14, 0.16))
	_add_box("Left_Pastel_Storefront", Vector3(-10.2, 3.0, -1.0), Vector3(6.0, 6.0, 25), Color(0.49, 0.34, 0.31))
	_add_box("Right_Pastel_Storefront", Vector3(10.2, 3.0, -1.0), Vector3(6.0, 6.0, 25), Color(0.31, 0.40, 0.43))
	for z in [-8.0, 0.0, 8.0]:
		_add_box("Alley_Neon_Left_" + str(z), Vector3(-6.95, 2.8, z), Vector3(0.08, 0.22, 2.8), Color(0.95, 0.36, 0.49))
		_add_box("Alley_Neon_Right_" + str(z), Vector3(6.95, 2.8, z), Vector3(0.08, 0.22, 2.8), Color(0.22, 0.72, 0.82))
		_add_area_light("Alley_Lamp_" + str(z), Vector3(0, 3.4, z), Color(0.54, 0.73, 1.0), 0.7)
	_add_box("Dumpster", Vector3(-5.2, 0.65, -5.0), Vector3(2.2, 1.3, 1.3), Color(0.16, 0.31, 0.25))
	_add_box("Loading_Door", Vector3(6.7, 1.7, -10.0), Vector3(0.15, 3.2, 4.0), Color(0.19, 0.24, 0.26))
	_add_box("Fire_Escape_Landing", Vector3(-6.7, 2.4, 4.0), Vector3(0.8, 0.12, 4.0), Color(0.15, 0.18, 0.2))

func _add_coffee_shop_details() -> void:
	# Low-rise Miami-style corner cafe, striped awning, glass frontage and street furniture.
	_add_box("Cafe_Facade", Vector3(0, 1.85, -11.0), Vector3(9.0, 3.7, 3.8), Color(0.72, 0.54, 0.39))
	_add_box("Cafe_Glass_Front", Vector3(0, 1.65, -8.98), Vector3(6.8, 2.5, 0.08), Color(0.20, 0.43, 0.48))
	_add_box("Cafe_Door", Vector3(3.45, 1.2, -8.92), Vector3(0.75, 2.4, 0.12), Color(0.28, 0.22, 0.18))
	_add_box("Cafe_Striped_Awning", Vector3(0, 3.05, -8.45), Vector3(10.2, 0.38, 1.25), Color(0.91, 0.62, 0.34))
	_add_box("Cafe_Sign", Vector3(0, 3.55, -12.98), Vector3(5.2, 0.6, 0.16), Color(0.19, 0.38, 0.35))
	_add_box("Cafe_Terrace_Table", Vector3(-4.2, 0.82, -5.4), Vector3(1.2, 0.12, 1.2), Color(0.30, 0.22, 0.18))
	_add_box("Cafe_Terrace_Chair", Vector3(-5.5, 0.48, -5.4), Vector3(0.55, 0.95, 0.55), Color(0.18, 0.23, 0.24))
	_add_box("Street_Palm_Trunk", Vector3(10.5, 2.3, -3.0), Vector3(0.55, 4.6, 0.55), Color(0.39, 0.29, 0.19))
	_add_area_light("Cafe_Warm_Interior", Vector3(0, 2.7, -10.0), Color(1.0, 0.66, 0.39), 1.4)

func _move_player(delta: float) -> void:
	var input_vector := Input.get_vector("move_left", "move_right", "move_forward", "move_back")
	if move_touch.length() > 0.08:
		input_vector = move_touch
	var speed := RUN_SPEED if running or Input.is_action_pressed("sprint") else WALK_SPEED
	var direction := Vector3(input_vector.x, 0.0, input_vector.y)
	direction = direction.rotated(Vector3.UP, camera_pivot.rotation.y)
	if direction.length() > 0.05:
		direction = direction.normalized()
		player.velocity.x = direction.x * speed
		player.velocity.z = direction.z * speed
		player.rotation.y = lerp_angle(player.rotation.y, atan2(-direction.x, -direction.z), delta * 9.0)
		walk_phase += delta * (12.0 if speed == RUN_SPEED else 8.0)
		var body_mesh := player.get_node_or_null("Body") as MeshInstance3D
		if body_mesh:
			body_mesh.position.y = 0.92 + abs(sin(walk_phase)) * 0.055
	else:
		player.velocity.x = move_toward(player.velocity.x, 0.0, WALK_SPEED * 7.0 * delta)
		player.velocity.z = move_toward(player.velocity.z, 0.0, WALK_SPEED * 7.0 * delta)
		var body_mesh := player.get_node_or_null("Body") as MeshInstance3D
		if body_mesh:
			body_mesh.position.y = move_toward(body_mesh.position.y, 0.92, delta * 2.0)
	if not player.is_on_floor():
		player.velocity.y -= GRAVITY * delta
	else:
		player.velocity.y = 0.0
	player.move_and_slide()

func _drive_vehicle(delta: float) -> void:
	if not is_instance_valid(car):
		in_vehicle = false
		return
	var input_vector := Input.get_vector("move_left", "move_right", "move_forward", "move_back")
	if move_touch.length() > 0.08:
		input_vector = move_touch
	var throttle := -input_vector.y
	if running or accelerate_touch or Input.is_action_pressed("accelerate"):
		throttle = maxf(throttle, 1.0)
	if aiming or Input.is_action_pressed("aim"):
		throttle = -1.0
	car.rotation.y += input_vector.x * delta * 1.55
	var forward := -car.global_transform.basis.z
	var drive_speed := 11.0 if throttle >= 0.0 else 5.0
	car.velocity.x = forward.x * throttle * drive_speed
	car.velocity.z = forward.z * throttle * drive_speed
	car.velocity.y = 0.0
	car.move_and_slide()
	player.global_position = car.global_position
	player.rotation.y = car.rotation.y

func _exit_vehicle() -> void:
	if not is_instance_valid(car):
		in_vehicle = false
		return
	in_vehicle = false
	player.global_position = car.global_position + car.global_transform.basis.x * 1.7
	player.velocity = Vector3.ZERO
	var body_mesh := player.get_node_or_null("Body") as MeshInstance3D
	var head_mesh := player.get_node_or_null("Head") as MeshInstance3D
	var collision := player.get_node_or_null("CollisionShape3D") as CollisionShape3D
	if body_mesh:
		body_mesh.visible = true
		body_mesh.position.y = 0.92
	if head_mesh:
		head_mesh.visible = true
	if collision:
		collision.disabled = false

func _input(event: InputEvent) -> void:
	if event is InputEventScreenTouch:
		if event.pressed and look_touch_id == -1 and event.position.x > get_viewport().get_visible_rect().size.x * 0.48 and event.position.y < get_viewport().get_visible_rect().size.y * 0.66:
			look_touch_id = event.index
			last_look = event.position
		elif not event.pressed and event.index == look_touch_id:
			look_touch_id = -1
	elif event is InputEventScreenDrag and event.index == look_touch_id:
		look_delta += event.position - last_look
		last_look = event.position
	elif event is InputEventMouseButton and event.button_index == MOUSE_BUTTON_RIGHT:
		if event.pressed:
			Input.mouse_mode = Input.MOUSE_MODE_CAPTURED
		else:
			Input.mouse_mode = Input.MOUSE_MODE_VISIBLE
	elif event is InputEventMouseMotion and Input.mouse_mode == Input.MOUSE_MODE_CAPTURED:
		look_delta += event.relative

func _setup_input_map() -> void:
	_add_key_action("move_forward", KEY_W)
	_add_key_action("move_back", KEY_S)
	_add_key_action("move_left", KEY_A)
	_add_key_action("move_right", KEY_D)
	_add_key_action("sprint", KEY_SHIFT)
	_add_key_action("interact", KEY_E)
	_add_key_action("threaten", KEY_F)
	_add_key_action("collect", KEY_Q)
	_add_key_action("jump", KEY_SPACE)
	_add_key_action("aim", KEY_CTRL)
	_add_key_action("accelerate", KEY_W)
	_add_key_action("look_left", KEY_LEFT)
	_add_key_action("look_right", KEY_RIGHT)
	_add_key_action("look_up", KEY_UP)
	_add_key_action("look_down", KEY_DOWN)
	_add_pad_button("interact", JOY_BUTTON_A)
	_add_pad_button("sprint", JOY_BUTTON_B)
	_add_pad_button("threaten", JOY_BUTTON_X)
	_add_pad_button("collect", JOY_BUTTON_Y)
	_add_pad_button("sprint", JOY_BUTTON_LEFT_STICK)
	_add_pad_motion("move_left", JOY_AXIS_LEFT_X, -1.0)
	_add_pad_motion("move_right", JOY_AXIS_LEFT_X, 1.0)
	_add_pad_motion("move_forward", JOY_AXIS_LEFT_Y, -1.0)
	_add_pad_motion("move_back", JOY_AXIS_LEFT_Y, 1.0)
	_add_pad_motion("look_left", JOY_AXIS_RIGHT_X, -1.0)
	_add_pad_motion("look_right", JOY_AXIS_RIGHT_X, 1.0)
	_add_pad_motion("look_up", JOY_AXIS_RIGHT_Y, -1.0)
	_add_pad_motion("look_down", JOY_AXIS_RIGHT_Y, 1.0)
	_add_pad_motion("aim", JOY_AXIS_TRIGGER_LEFT, 1.0)
	_add_pad_motion("accelerate", JOY_AXIS_TRIGGER_RIGHT, 1.0)

func _add_key_action(action: String, key: Key) -> void:
	if not InputMap.has_action(action):
		InputMap.add_action(action)
	var event := InputEventKey.new()
	event.keycode = key
	InputMap.action_add_event(action, event)

func _add_pad_button(action: String, button: JoyButton) -> void:
	if not InputMap.has_action(action):
		InputMap.add_action(action)
	var event := InputEventJoypadButton.new()
	event.button_index = button
	InputMap.action_add_event(action, event)

func _add_pad_motion(action: String, axis: JoyAxis, value: float) -> void:
	if not InputMap.has_action(action):
		InputMap.add_action(action)
	var event := InputEventJoypadMotion.new()
	event.axis = axis
	event.axis_value = value
	InputMap.action_add_event(action, event)

func _create_player() -> void:
	player = CharacterBody3D.new()
	player.name = "Lucia_Player"
	add_child(player)
	var collision := CollisionShape3D.new()
	var capsule := CapsuleShape3D.new()
	capsule.radius = 0.34
	capsule.height = 1.82
	collision.shape = capsule
	collision.position.y = 0.91
	player.add_child(collision)
	var body := MeshInstance3D.new()
	body.name = "Body"
	var body_mesh := CapsuleMesh.new()
	body_mesh.radius = 0.34
	body_mesh.height = 1.82
	body.mesh = body_mesh
	body.position.y = 0.92
	body.material_override = _material(Color(0.72, 0.34, 0.43))
	player.add_child(body)
	var head := MeshInstance3D.new()
	var head_mesh := SphereMesh.new()
	head_mesh.radius = 0.22
	head_mesh.height = 0.44
	head.name = "Head"
	head.mesh = head_mesh
	head.position = Vector3(0, 1.92, 0)
	head.material_override = _material(Color(0.78, 0.58, 0.45))
	player.add_child(head)
	camera_pivot = Node3D.new()
	camera_pivot.position.y = 1.45
	player.add_child(camera_pivot)
	camera = Camera3D.new()
	camera.position = Vector3(0, 2.25, 5.2)
	camera.rotation.x = -0.28
	camera.current = true
	camera_pivot.add_child(camera)

func _create_hud() -> void:
	var layer := CanvasLayer.new()
	add_child(layer)
	var root := Control.new()
	root.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	root.mouse_filter = Control.MOUSE_FILTER_IGNORE
	layer.add_child(root)

	mission_label = Label.new()
	mission_label.position = Vector2(26, 18)
	mission_label.add_theme_font_size_override("font_size", 22)
	mission_label.add_theme_color_override("font_color", Color(1.0, 0.38, 0.66))
	root.add_child(mission_label)

	hint_label = Label.new()
	hint_label.position = Vector2(28, 54)
	hint_label.size = Vector2(600, 60)
	hint_label.add_theme_font_size_override("font_size", 17)
	hint_label.add_theme_color_override("font_color", Color(0.94, 0.96, 1.0))
	root.add_child(hint_label)

	stick = Control.new()
	stick.set_script(VirtualStick)
	stick.position = Vector2(28, -190)
	stick.size = Vector2(170, 170)
	stick.set_anchors_and_offsets_preset(Control.PRESET_BOTTOM_LEFT, Control.PRESET_MODE_KEEP_SIZE)
	stick.connect("vector_changed", func(value: Vector2): move_touch = Vector2(value.x, value.y))
	root.add_child(stick)

	var buttons := VBoxContainer.new()
	buttons.position = Vector2(-226, -312)
	buttons.size = Vector2(210, 300)
	buttons.add_theme_constant_override("separation", 8)
	buttons.set_anchors_and_offsets_preset(Control.PRESET_BOTTOM_RIGHT, Control.PRESET_MODE_KEEP_SIZE)
	root.add_child(buttons)

	_add_button(buttons, "L2  ПРИЦЕЛ", func(): aiming = true, func(): aiming = false)
	_add_button(buttons, "□  УГРОЖАТЬ / QTE", _threat_action)
	collect_button = _add_button(buttons, "△  ДЕЙСТВИЕ", _collect_action)
	_add_button(buttons, "×  ВЗАИМ. / ПРЫЖОК", _cross_action)
	_add_button(buttons, "○  БЕГ (УДЕРЖИВАТЬ)", func(): running = true, func(): running = false)
	_add_button(buttons, "R2  ГАЗ", func(): accelerate_touch = true, func(): accelerate_touch = false)

	var back := Button.new()
	back.text = "ПЕРЕЗАПУСК"
	back.position = Vector2(-110, 18)
	back.size = Vector2(90, 42)
	back.set_anchors_and_offsets_preset(Control.PRESET_TOP_RIGHT, Control.PRESET_MODE_KEEP_SIZE)
	back.pressed.connect(func(): get_tree().reload_current_scene())
	root.add_child(back)

func _add_button(parent: VBoxContainer, title: String, pressed: Callable, released: Callable = Callable()) -> Button:
	var button := Button.new()
	button.text = title
	button.custom_minimum_size = Vector2(198, 40)
	button.add_theme_font_size_override("font_size", 14)
	button.add_theme_color_override("font_color", Color(0.96, 0.97, 1.0))
	button.add_theme_stylebox_override("normal", _button_style(Color(0.08, 0.12, 0.2, 0.88)))
	button.add_theme_stylebox_override("hover", _button_style(Color(0.18, 0.31, 0.43, 0.95)))
	button.button_down.connect(pressed)
	if released.is_valid():
		button.button_up.connect(released)
	else:
		button.button_up.connect(func(): pass)
	parent.add_child(button)
	return button

func _button_style(color: Color) -> StyleBoxFlat:
	var style := StyleBoxFlat.new()
	style.bg_color = color
	style.corner_radius_top_left = 12
	style.corner_radius_top_right = 12
	style.corner_radius_bottom_left = 12
	style.corner_radius_bottom_right = 12
	style.border_width_left = 1
	style.border_width_right = 1
	style.border_width_top = 1
	style.border_width_bottom = 1
	style.border_color = Color(0.42, 0.82, 0.95, 0.8)
	return style

func _build_stage() -> void:
	if is_instance_valid(level_root):
		level_root.queue_free()
	level_root = Node3D.new()
	level_root.name = "Level_" + str(stage)
	add_child(level_root)
	police_active = false
	ending_triggered = false
	in_vehicle = false
	accelerate_touch = false
	car = null
	police = null
	var player_body := player.get_node_or_null("Body") as MeshInstance3D
	var player_head := player.get_node_or_null("Head") as MeshInstance3D
	var player_collision := player.get_node_or_null("CollisionShape3D") as CollisionShape3D
	if player_body: player_body.visible = true
	if player_head: player_head.visible = true
	if player_collision: player_collision.disabled = false
	_add_box("Ground", Vector3(0, -0.35, 0), Vector3(100, 0.7, 100), Color(0.24, 0.27, 0.29))
	_build_location_visuals()

	match stage:
		0:
			_add_prison_details()
			_add_box("Bunk", Vector3(-4, 0.55, -3), Vector3(3.2, 1.1, 1.2), Color(0.34, 0.39, 0.44))
			_add_box("Bunk2", Vector3(4, 0.55, 3), Vector3(3.2, 1.1, 1.2), Color(0.34, 0.39, 0.44))
			_add_box("Bars", Vector3(0, 1.6, -6.5), Vector3(8, 3.2, 0.18), Color(0.55, 0.62, 0.67))
			_add_npc("Cellmate", Vector3(4, 0, -2), Color(0.58, 0.42, 0.62))
			goal = Vector3(4, 0, -2)
			player.position = Vector3(-4, 0.1, 5)
		1:
			_add_corridor_details()
			_add_box("HallPartitionA", Vector3(-8, 1.3, 0), Vector3(0.4, 2.6, 24), Color(0.34, 0.4, 0.46))
			_add_box("HallPartitionB", Vector3(8, 1.3, 0), Vector3(0.4, 2.6, 24), Color(0.34, 0.4, 0.46))
			_add_box("OfficeDoor", Vector3(0, 1.3, -11), Vector3(4, 2.6, 0.25), Color(0.45, 0.33, 0.28))
			_add_npc("CO_Wilson", Vector3(0, 0, -7), Color(0.2, 0.35, 0.62))
			_add_npc("Stefanie_Gates", Vector3(0, 0, -10), Color(0.58, 0.38, 0.64))
			goal = Vector3(0, 0, -10)
			player.position = Vector3(0, 0.1, 7)
		2, 3, 4:
			_add_moneyshift_details()
			_add_box("StoreCounter", Vector3(0, 0.65, -5), Vector3(10, 1.3, 1.1), Color(0.45, 0.3, 0.22))
			_add_box("CashierWall", Vector3(0, 2, -8), Vector3(12, 4, 0.3), Color(0.45, 0.38, 0.34))
			_add_box("DisplayShelf", Vector3(-8, 1, -2), Vector3(1, 2, 8), Color(0.3, 0.34, 0.39))
			_add_npc("Teller", Vector3(0, 0, -7), Color(0.28, 0.52, 0.48))
			goal = Vector3(0, 0, -5)
			player.position = Vector3(0, 0.1, 7)
		5:
			_add_alley_details()
			_add_box("AlleyWallA", Vector3(-7, 2, 0), Vector3(0.5, 4, 24), Color(0.28, 0.31, 0.34))
			_add_box("AlleyWallB", Vector3(7, 2, 0), Vector3(0.5, 4, 24), Color(0.34, 0.29, 0.3))
			_add_box("Garage", Vector3(4.5, 1.6, -11), Vector3(5, 3.2, 2), Color(0.43, 0.38, 0.32))
			_create_escape_car(Vector3(3, 0.1, 4))
			_add_box("Skip", Vector3(-3, 0.7, -3), Vector3(2.2, 1.4, 1.4), Color(0.28, 0.42, 0.35))
			_add_npc("PoliceOfficer", Vector3(-5, 0, 7), Color(0.13, 0.24, 0.58))
			goal = Vector3(0, 0, -10)
			player.position = Vector3(0, 0.1, 8)
			police = _make_npc("PolicePursuit", Vector3(-5, 0, 7), Color(0.1, 0.25, 0.8))
			level_root.add_child(police)
			police_active = true
		6:
			_add_coffee_shop_details()
			_add_box("Cafe", Vector3(0, 1.7, -11), Vector3(9, 3.4, 4), Color(0.56, 0.31, 0.28))
			_add_box("CafeAwning", Vector3(0, 3.1, -8.7), Vector3(10, 0.4, 1), Color(0.9, 0.55, 0.25))
			_add_box("CafeWindow", Vector3(0, 1.8, -8.85), Vector3(4, 1.3, 0.12), Color(0.2, 0.55, 0.62))
			_add_npc("PoliceOfficer", Vector3(1.2, 0, -7.5), Color(0.13, 0.24, 0.58))
			var child_npc := _add_npc("Tommy", Vector3(-1.2, 0, -7.5), Color(0.78, 0.56, 0.36))
			child_npc.scale = Vector3(0.58, 0.58, 0.58)
			_add_box("CarA", Vector3(-7, 0.65, -2), Vector3(3.6, 1.3, 2), Color(0.13, 0.28, 0.42))
			goal = Vector3(0, 0, -7.2)
			player.position = Vector3(0, 0.1, 8)
		7:
			_build_vicestreet()
			_add_box("Safehouse_Garage", Vector3(0, 1.8, -30), Vector3(10, 3.6, 2.0), Color(0.16, 0.24, 0.29))
			_add_box("Safehouse_Door", Vector3(0, 1.4, -28.9), Vector3(3.4, 2.8, 0.12), Color(0.12, 0.18, 0.2))
			_add_box("Safehouse_Neon", Vector3(0, 3.4, -28.85), Vector3(5.2, 0.22, 0.12), Color(0.95, 0.28, 0.62))
			_create_escape_car(Vector3(3, 0.1, 4))
			_add_npc("Roadside_Witness", Vector3(-5, 0, -12), Color(0.72, 0.49, 0.31))
			goal = Vector3(0, 0, -27)
			player.position = Vector3(0, 0.1, 8)
			police = _make_npc("PolicePursuit_Chapter2", Vector3(-5, 0, 10), Color(0.1, 0.25, 0.8))
			level_root.add_child(police)
			police_active = true
		8:
			_build_coffee_shop_street()
			goal = Vector3.ZERO
			player.position = Vector3(0, 0.1, 5)
		_:
			goal = Vector3.ZERO
			player.position = Vector3.ZERO

	player.velocity = Vector3.ZERO
	var marker := MeshInstance3D.new()
	var marker_mesh := CylinderMesh.new()
	marker_mesh.top_radius = 0.75
	marker_mesh.bottom_radius = 0.75
	marker_mesh.height = 0.08
	marker.mesh = marker_mesh
	marker.position = goal + Vector3(0, 0.06, 0)
	marker.material_override = _material(Color(1.0, 0.74, 0.22, 0.78))
	level_root.add_child(marker)
	camera_pivot.rotation = Vector3(-0.2, 0.0, 0.0)


func _setup_world_visuals() -> void:
	var world := WorldEnvironment.new()
	var environment := Environment.new()
	environment.background_mode = Environment.BG_SKY
	var sky := Sky.new()
	var sky_mat := ProceduralSkyMaterial.new()
	sky_mat.sky_top_color = Color(0.055, 0.16, 0.29)
	sky_mat.sky_horizon_color = Color(0.72, 0.48, 0.32)
	sky_mat.ground_bottom_color = Color(0.055, 0.065, 0.075)
	sky_mat.ground_horizon_color = Color(0.28, 0.22, 0.18)
	sky.sky_material = sky_mat
	environment.sky = sky
	environment.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	environment.ambient_light_color = Color(0.62, 0.68, 0.78)
	environment.ambient_light_energy = 0.72
	environment.tonemap_mode = Environment.TONE_MAPPER_FILMIC
	environment.tonemap_exposure = 1.15
	environment.fog_enabled = true
	environment.fog_light_color = Color(0.56, 0.48, 0.4)
	environment.fog_density = 0.0018
	world.environment = environment
	add_child(world)
	var sun := DirectionalLight3D.new()
	sun.name = "LeonidaSun"
	sun.rotation_degrees = Vector3(-48, -32, 0)
	sun.light_color = Color(1.0, 0.79, 0.62)
	sun.light_energy = 1.45
	sun.shadow_enabled = true
	sun.directional_shadow_max_distance = 55.0
	add_child(sun)
	var fill := OmniLight3D.new()
	fill.name = "SoftWorldFill"
	fill.position = Vector3(0, 7, 0)
	fill.light_color = Color(0.55, 0.7, 1.0)
	fill.light_energy = 0.65
	fill.omni_range = 38.0
	add_child(fill)

func _build_location_visuals() -> void:
	match stage:
		0:
			_build_prison_cell()
		1:
			_build_prison_corridor()
		2, 3, 4:
			_build_loan_store()
		5, 7:
			_build_vicestreet()
		6:
			_build_coffee_shop_street()

func _add_visual_box(label: String, pos: Vector3, size: Vector3, color: Color, roughness: float = 0.72) -> MeshInstance3D:
	var mesh_instance := MeshInstance3D.new()
	mesh_instance.name = label
	var mesh := BoxMesh.new()
	mesh.size = size
	mesh_instance.mesh = mesh
	var mat := StandardMaterial3D.new()
	mat.albedo_color = color
	mat.roughness = roughness
	mesh_instance.material_override = mat
	mesh_instance.position = pos
	level_root.add_child(mesh_instance)
	return mesh_instance

func _add_cylinder_visual(label: String, pos: Vector3, radius: float, height: float, color: Color) -> void:
	var item := MeshInstance3D.new()
	item.name = label
	var mesh := CylinderMesh.new()
	mesh.top_radius = radius
	mesh.bottom_radius = radius
	mesh.height = height
	item.mesh = mesh
	var mat := StandardMaterial3D.new()
	mat.albedo_color = color
	mat.roughness = 0.8
	item.material_override = mat
	item.position = pos
	level_root.add_child(item)

func _add_area_light(pos: Vector3, color: Color, energy: float, radius: float) -> void:
	var light := OmniLight3D.new()
	light.position = pos
	light.light_color = color
	light.light_energy = energy
	light.omni_range = radius
	level_root.add_child(light)

func _build_prison_cell() -> void:
	_add_visual_box("Cell_BackWall", Vector3(0, 2.2, -9), Vector3(20, 4.4, 0.5), Color(0.32, 0.37, 0.39))
	_add_visual_box("Cell_LeftWall", Vector3(-9.8, 2.2, 0), Vector3(0.4, 4.4, 18), Color(0.25, 0.3, 0.32))
	_add_visual_box("Cell_RightWall", Vector3(9.8, 2.2, 0), Vector3(0.4, 4.4, 18), Color(0.25, 0.3, 0.32))
	_add_visual_box("Cell_Ceiling", Vector3(0, 4.45, 0), Vector3(20, 0.25, 18), Color(0.42, 0.44, 0.42))
	_add_visual_box("WindowGlow", Vector3(0, 2.8, -8.7), Vector3(5.2, 2.0, 0.08), Color(0.42, 0.62, 0.7))
	for x in [-2.5, -1.65, -0.8, 0, 0.8, 1.65, 2.5]:
		_add_cylinder_visual("WindowBar", Vector3(x, 2.8, -8.55), 0.045, 2.2, Color(0.65, 0.68, 0.66))
	_add_visual_box("BunkFrame_A", Vector3(-5.3, 0.62, -2.0), Vector3(3.2, 0.22, 1.5), Color(0.12, 0.15, 0.17))
	_add_visual_box("Mattress_A", Vector3(-5.3, 0.82, -2.0), Vector3(3.0, 0.22, 1.35), Color(0.56, 0.58, 0.53))
	_add_visual_box("BunkFrame_B", Vector3(5.0, 0.62, 2.5), Vector3(3.0, 0.22, 1.5), Color(0.12, 0.15, 0.17))
	_add_visual_box("Mattress_B", Vector3(5.0, 0.82, 2.5), Vector3(2.8, 0.22, 1.3), Color(0.58, 0.52, 0.45))
	_add_visual_box("CellTable", Vector3(1.5, 0.85, 1.2), Vector3(2.0, 0.12, 1.0), Color(0.28, 0.25, 0.2))
	_add_area_light(Vector3(0, 3.8, 0), Color(1.0, 0.82, 0.62), 1.2, 14.0)
	_add_visual_box("CellDoor", Vector3(0, 1.5, 8.7), Vector3(3.2, 3.0, 0.16), Color(0.17, 0.22, 0.24))

func _build_prison_corridor() -> void:
	_add_visual_box("Hall_LeftWall", Vector3(-9, 2.1, 0), Vector3(0.35, 4.2, 38), Color(0.32, 0.36, 0.36))
	_add_visual_box("Hall_RightWall", Vector3(9, 2.1, 0), Vector3(0.35, 4.2, 38), Color(0.32, 0.36, 0.36))
	_add_visual_box("Hall_Ceiling", Vector3(0, 4.25, 0), Vector3(18, 0.25, 38), Color(0.39, 0.41, 0.38))
	for z in [-12, -5, 2, 9]:
		_add_visual_box("FluorescentPanel", Vector3(0, 4.05, z), Vector3(4.0, 0.08, 1.0), Color(0.85, 0.91, 0.83))
		_add_area_light(Vector3(0, 3.8, z), Color(0.76, 0.88, 1.0), 1.15, 10.0)
	for x in [-6.5, 6.5]:
		for z in [-10, -2, 6]:
			_add_visual_box("CellDoorPanel", Vector3(x, 1.35, z), Vector3(2.4, 2.7, 0.16), Color(0.17, 0.23, 0.25))
			for bar_x in [-0.75, -0.25, 0.25, 0.75]:
				_add_cylinder_visual("DoorBars", Vector3(x + bar_x, 1.4, z - 0.1), 0.035, 2.1, Color(0.65, 0.68, 0.65))
	_add_visual_box("CounselorDoor", Vector3(0, 1.5, -16), Vector3(4.0, 3.0, 0.2), Color(0.28, 0.19, 0.15))
	_add_visual_box("Desk", Vector3(0, 0.85, -11), Vector3(4.5, 0.18, 1.8), Color(0.28, 0.19, 0.13))
	_add_visual_box("DeskFront", Vector3(0, 0.45, -10.25), Vector3(4.5, 0.8, 0.18), Color(0.22, 0.15, 0.12))

func _build_loan_store() -> void:
	_add_visual_box("Store_BackWall", Vector3(0, 2.6, -10), Vector3(22, 5.2, 0.35), Color(0.75, 0.69, 0.57))
	_add_visual_box("Store_LeftWall", Vector3(-10.8, 2.6, -1), Vector3(0.35, 5.2, 18), Color(0.63, 0.59, 0.5))
	_add_visual_box("Store_RightWall", Vector3(10.8, 2.6, -1), Vector3(0.35, 5.2, 18), Color(0.63, 0.59, 0.5))
	_add_visual_box("Store_Ceiling", Vector3(0, 5.25, -1), Vector3(22, 0.25, 18), Color(0.55, 0.53, 0.47))
	_add_visual_box("Store_CounterTop", Vector3(0, 1.25, -6.2), Vector3(9, 0.18, 1.6), Color(0.19, 0.16, 0.13))
	_add_visual_box("Store_CounterFront", Vector3(0, 0.62, -5.55), Vector3(9, 1.2, 0.22), Color(0.42, 0.29, 0.19))
	_add_visual_box("TellerWindow", Vector3(0, 2.5, -9.72), Vector3(5.5, 1.5, 0.12), Color(0.18, 0.31, 0.32))
	_add_visual_box("CashHereSign", Vector3(0, 3.65, -9.65), Vector3(5.2, 0.65, 0.12), Color(0.12, 0.35, 0.29))
	_add_visual_box("StoreLogo", Vector3(0, 4.65, -9.65), Vector3(7.5, 0.55, 0.12), Color(0.73, 0.47, 0.18))
	for x in [-8.5, 8.5]:
		_add_visual_box("StorePoster", Vector3(x, 2.6, -9.72), Vector3(1.5, 2.2, 0.12), Color(0.35, 0.43, 0.38))
	for x in [-8, -5, 5, 8]:
		_add_area_light(Vector3(x, 4.7, -1), Color(1.0, 0.83, 0.65), 0.85, 9.0)
	_add_visual_box("WaitingBench", Vector3(-7.5, 0.55, 1.5), Vector3(3.2, 0.35, 0.8), Color(0.22, 0.18, 0.15))

func _build_vicestreet() -> void:
	_add_visual_box("Road", Vector3(0, 0.015, 0), Vector3(32, 0.08, 70), Color(0.075, 0.085, 0.095))
	_add_visual_box("Sidewalk_L", Vector3(-11, 0.08, 0), Vector3(4, 0.18, 70), Color(0.53, 0.49, 0.4))
	_add_visual_box("Sidewalk_R", Vector3(11, 0.08, 0), Vector3(4, 0.18, 70), Color(0.53, 0.49, 0.4))
	for z in range(-30, 31, 8):
		_add_visual_box("LaneDash", Vector3(0, 0.07, z), Vector3(0.16, 0.025, 3.2), Color(0.88, 0.77, 0.55))
	for side in [-1, 1]:
		for z in [-25, -12, 2, 16, 29]:
			var h := 7.0 + float(abs(z) % 4)
			var facade_color := Color(0.78, 0.54, 0.38) if side < 0 else Color(0.47, 0.58, 0.62)
			_add_visual_box("ViceCity_Building", Vector3(side * 17, h * 0.5, z), Vector3(9, h, 9), facade_color)
			_add_visual_box("FacadeRoofTrim", Vector3(side * 17, h + 0.12, z), Vector3(9.2, 0.25, 9.2), Color(0.91, 0.66, 0.42))
			for floor_y in [2.0, 4.2, 6.2]:
				for win_x in [-2.5, 0, 2.5]:
					_add_visual_box("LitWindow", Vector3(side * 17 + win_x, floor_y, z - 4.56), Vector3(1.55, 1.15, 0.08), Color(0.23, 0.55, 0.63))
		for z in [-19, 8, 25]:
			_add_cylinder_visual("PalmTrunk", Vector3(side * 10.5, 2.2, z), 0.22, 4.4, Color(0.39, 0.25, 0.15))
			for a in range(0, 360, 60):
				var frond := _add_visual_box("PalmFrond", Vector3(side * 10.5 + cos(deg_to_rad(a)) * 1.15, 4.4, z + sin(deg_to_rad(a)) * 1.15), Vector3(0.22, 0.12, 2.6), Color(0.18, 0.38, 0.22))
				frond.rotation.y = deg_to_rad(a)
	_add_visual_box("AlleyDumpster", Vector3(-5.8, 0.7, -7), Vector3(2.0, 1.4, 2.4), Color(0.16, 0.32, 0.27))
	_add_visual_box("FireEscape", Vector3(6.6, 3.4, -1), Vector3(0.25, 0.18, 5), Color(0.15, 0.18, 0.2))
	_add_area_light(Vector3(0, 6, 0), Color(0.42, 0.66, 1.0), 1.1, 22.0)

func _build_coffee_shop_street() -> void:
	_build_vicestreet()
	_add_visual_box("Cafe_Facade", Vector3(0, 2.2, -11), Vector3(10, 4.4, 1.0), Color(0.83, 0.69, 0.49))
	_add_visual_box("Cafe_Glass", Vector3(0, 1.9, -10.43), Vector3(6.2, 2.5, 0.08), Color(0.15, 0.39, 0.45))
	_add_visual_box("Cafe_Door", Vector3(3.8, 1.5, -10.38), Vector3(1.25, 3.0, 0.12), Color(0.27, 0.19, 0.14))
	_add_visual_box("Cafe_Awning", Vector3(0, 3.8, -9.9), Vector3(11, 0.55, 1.6), Color(0.75, 0.24, 0.22))
	_add_visual_box("Cafe_Sign", Vector3(0, 4.55, -10.38), Vector3(7.5, 0.65, 0.12), Color(0.14, 0.27, 0.25))
	_add_visual_box("Cafe_Terrace", Vector3(-4.5, 0.65, -6.8), Vector3(4.0, 0.12, 2.8), Color(0.32, 0.25, 0.19))
	for x in [-5.5, -3.5]:
		_add_cylinder_visual("CafeTableLeg", Vector3(x, 0.35, -6.8), 0.07, 0.65, Color(0.12, 0.12, 0.12))
		_add_cylinder_visual("CafeTable", Vector3(x, 0.72, -6.8), 0.62, 0.1, Color(0.23, 0.17, 0.13))
	_add_area_light(Vector3(0, 4.0, -8.5), Color(1.0, 0.62, 0.36), 1.4, 15.0)


func _create_minimap(root: Control) -> void:
	var panel := PanelContainer.new()
	panel.name = "ViceCityRadar"
	panel.position = Vector2(-198, 18)
	panel.size = Vector2(176, 142)
	panel.set_anchors_and_offsets_preset(Control.PRESET_TOP_RIGHT, Control.PRESET_MODE_KEEP_SIZE)
	var style := StyleBoxFlat.new()
	style.bg_color = Color(0.035, 0.075, 0.095, 0.88)
	style.border_color = Color(0.32, 0.73, 0.78, 0.9)
	style.set_border_width_all(2)
	style.set_corner_radius_all(8)
	panel.add_theme_stylebox_override("panel", style)
	root.add_child(panel)
	var radar := Control.new()
	radar.custom_minimum_size = Vector2(170, 136)
	panel.add_child(radar)
	var grid := ColorRect.new()
	grid.color = Color(0.13, 0.24, 0.27, 0.8)
	grid.position = Vector2(8, 8)
	grid.size = Vector2(154, 104)
	radar.add_child(grid)
	for x in [46.0, 84.0, 122.0]:
		var line := ColorRect.new()
		line.color = Color(0.28, 0.39, 0.4, 0.75)
		line.position = Vector2(x, 8)
		line.size = Vector2(1.0, 104)
		radar.add_child(line)
	for y in [42.0, 76.0]:
		var line := ColorRect.new()
		line.color = Color(0.28, 0.39, 0.4, 0.75)
		line.position = Vector2(8, y)
		line.size = Vector2(154, 1.0)
		radar.add_child(line)
	radar_goal = ColorRect.new()
	radar_goal.color = Color(1.0, 0.72, 0.22)
	radar_goal.size = Vector2(9, 9)
	radar.add_child(radar_goal)
	radar_player = ColorRect.new()
	radar_player.color = Color(0.35, 0.9, 1.0)
	radar_player.size = Vector2(9, 9)
	radar.add_child(radar_player)
	radar_label = Label.new()
	radar_label.text = "N  /  ЦЕЛЬ"
	radar_label.position = Vector2(9, 114)
	radar_label.add_theme_font_size_override("font_size", 11)
	radar_label.add_theme_color_override("font_color", Color(0.8, 0.91, 0.91))
	radar.add_child(radar_label)

func _update_minimap() -> void:
	if not is_instance_valid(radar_player) or not is_instance_valid(radar_goal) or player == null:
		return
	var center := Vector2(85, 60)
	var scale_factor := 3.2
	var relative_player := Vector2(player.global_position.x, player.global_position.z)
	var relative_goal := Vector2(goal.x, goal.z)
	radar_player.position = center + Vector2(relative_player.x, relative_player.y) * scale_factor - radar_player.size * 0.5
	radar_goal.position = center + Vector2(relative_goal.x, relative_goal.y) * scale_factor - radar_goal.size * 0.5
	radar_player.position.x = clampf(radar_player.position.x, 10, 151)
	radar_player.position.y = clampf(radar_player.position.y, 10, 99)
	radar_goal.position.x = clampf(radar_goal.position.x, 10, 151)
	radar_goal.position.y = clampf(radar_goal.position.y, 10, 99)
	radar_label.text = "N ↑   •   " + str(int(player.global_position.distance_to(goal))) + " м ДО ЦЕЛИ"

func _create_escape_car(position: Vector3) -> void:
	car = CharacterBody3D.new()
	car.name = "EscapeCar"
	car.position = position
	var collision := CollisionShape3D.new()
	var shape := BoxShape3D.new()
	shape.size = Vector3(2.1, 1.1, 4.1)
	collision.shape = shape
	collision.position.y = 0.62
	car.add_child(collision)
	var shell := MeshInstance3D.new()
	var shell_mesh := BoxMesh.new()
	shell_mesh.size = shape.size
	shell.mesh = shell_mesh
	shell.position.y = 0.62
	shell.material_override = _material(Color(0.12, 0.3, 0.48))
	car.add_child(shell)
	for x in [-1.0, 1.0]:
		for z in [-1.25, 1.25]:
			var wheel := MeshInstance3D.new()
			var wheel_mesh := CylinderMesh.new()
			wheel_mesh.top_radius = 0.34
			wheel_mesh.bottom_radius = 0.34
			wheel_mesh.height = 0.24
			wheel.mesh = wheel_mesh
			wheel.rotation.z = PI / 2.0
			wheel.position = Vector3(x * 1.03, 0.34, z)
			wheel.material_override = _material(Color(0.035, 0.04, 0.05))
			car.add_child(wheel)
	level_root.add_child(car)

func _add_box(label: String, position: Vector3, dimensions: Vector3, color: Color) -> void:
	var body := StaticBody3D.new()
	body.name = label
	body.position = position
	var mesh := MeshInstance3D.new()
	var box := BoxMesh.new()
	box.size = dimensions
	mesh.mesh = box
	mesh.material_override = _material(color)
	body.add_child(mesh)
	var collision := CollisionShape3D.new()
	var shape := BoxShape3D.new()
	shape.size = dimensions
	collision.shape = shape
	body.add_child(collision)
	level_root.add_child(body)

func _add_npc(label: String, position: Vector3, color: Color) -> Node3D:
	var npc := _make_npc(label, position, color)
	level_root.add_child(npc)
	return npc

func _make_npc(label: String, position: Vector3, color: Color) -> Node3D:
	var npc := Node3D.new()
	npc.name = label
	npc.position = position
	var body := MeshInstance3D.new()
	var capsule := CapsuleMesh.new()
	capsule.radius = 0.34
	capsule.height = 1.8
	body.mesh = capsule
	body.position.y = 0.9
	body.material_override = _material(color)
	npc.add_child(body)
	var head := MeshInstance3D.new()
	var sphere := SphereMesh.new()
	sphere.radius = 0.21
	sphere.height = 0.42
	head.mesh = sphere
	head.position.y = 1.86
	head.material_override = _material(Color(0.76, 0.57, 0.44))
	npc.add_child(head)
	return npc

func _material(color: Color) -> StandardMaterial3D:
	var material := StandardMaterial3D.new()
	material.albedo_color = color
	material.roughness = 0.82
	return material

func _near_goal() -> bool:
	return player.global_position.distance_to(goal) < 2.7

func _cross_action() -> void:
	if stage == 5 or stage == 6 or stage == 7:
		if in_vehicle:
			_exit_vehicle()
		else:
			_jump()
	else:
		_interact()

func _interact() -> void:
	if stage >= 8:
		return
	if not _near_goal():
		_show_hint("Подойди ближе к отмеченной цели.")
		return
	if stage == 0:
		await _advance_stage("Люсия поговорила с сокамерницей. Приходит CO Wilson.")
	elif stage == 1:
		await _advance_stage("Кабинет консультанта. Воспоминание переносит Люсию к ограблению.")
	elif stage == 5:
		_show_hint("Доберись до выхода из переулка.")
	elif stage == 6:
		_show_hint("Вернись к кофейне: арест произойдёт автоматически.")
	else:
		_show_hint("Сейчас используй контекстную кнопку на экране.")

func _threat_action() -> void:
	if stage == 2:
		if not aiming and not Input.is_action_pressed("aim"):
			_show_hint("Удерживай L2 / ПРИЦЕЛ, затем нажми □.")
			return
		if not _near_goal():
			_show_hint("Подойди к стойке кассы.")
			return
		await _advance_stage("Кассир отдаёт деньги. Забери их кнопкой △.")
	elif stage == 4:
		qte_count += 1
		if qte_count >= 3:
			await _advance_stage("Люсия вырывается и убегает от полиции.")
		else:
			_show_hint("Освободись от захвата: " + str(3 - qte_count) + " нажатия.")
	else:
		_show_hint("Действие сейчас недоступно.")

func _collect_action() -> void:
	if stage == 5 or stage == 7:
		if not is_instance_valid(car) or player.global_position.distance_to(car.global_position) > 3.2:
			_show_hint("Подойди к машине и нажми △, чтобы сесть за руль.")
			return
		in_vehicle = true
		player.global_position = car.global_position
		var body_mesh := player.get_node_or_null("Body") as MeshInstance3D
		var head_mesh := player.get_node_or_null("Head") as MeshInstance3D
		var collision := player.get_node_or_null("CollisionShape3D") as CollisionShape3D
		if body_mesh: body_mesh.visible = false
		if head_mesh: head_mesh.visible = false
		if collision: collision.disabled = true
		_show_hint("За рулём: левый стик — поворот/движение, R2 — газ, L2 — тормоз/назад, × — выйти.")
		return
	if stage != 3:
		_show_hint("Сейчас нечего подбирать.")
		return
	if not _near_goal():
		_show_hint("Подойди к стойке и забери деньги.")
		return
	await _advance_stage("Деньги собраны. Начинается борьба с посетителем.")

func _jump() -> void:
	if player.is_on_floor():
		player.velocity.y = 6.0

func _return_to_counselor() -> void:
	_show_hint("Короткая кат-сцена: рассказ Люсии возвращается в кабинет консультанта. Затем открывается финальный игровой отрезок.")
	await _advance_stage("Возвращение к кофейне. Найди отмеченный вход.")

func _finish_prologue() -> void:
	_show_hint("Пакет с краской раскрывается. Люсию задерживают; пролог завершён.")
	await _advance_stage("Пролог завершён. Глава 2: доберись до убежища через ночной город.")

func _finish_second_mission() -> void:
	_show_hint("Ты добрался до убежища. Полиция потеряла след.")
	await _advance_stage("NEON RUN завершена. Это оригинальная игровая глава VODKA PORT.")

func _advance_stage(message: String) -> void:
	_show_hint(message)
	await get_tree().create_timer(1.0).timeout
	stage = mini(stage + 1, 8)
	if stage == 4:
		qte_count = 0
	_build_stage()
	_update_hud()
	# Every new chapter/mission gets its own visible intro before control returns.
	await _play_mission_intro_cutscene()

func _show_hint(message: String) -> void:
	hint_label.text = message

func _update_hud() -> void:
	mission_label.text = stage_title[stage]
	hint_label.text = objective_text[stage]
	if is_instance_valid(collect_button):
		if stage == 3:
			collect_button.text = "△  ЗАБРАТЬ"
		elif stage == 5 or stage == 7:
			collect_button.text = "△  СЕСТЬ В АВТО"
		else:
			collect_button.text = "△  ДЕЙСТВИЕ"