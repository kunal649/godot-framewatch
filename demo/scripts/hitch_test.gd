extends Node3D

const INITIAL_OBJECTS := 600
const OBJECTS_PER_BATCH := 300
const MAX_OBJECTS := 2400
const GRID_COLUMNS := 30
const GRID_SPACING := 0.95

var _extension_resource: Resource
var _instances: Array[MeshInstance3D] = []
var _materials: Array[StandardMaterial3D] = []
var _cube_mesh := BoxMesh.new()
var _motion_enabled := true
var _stats_label: Label
var _add_button: Button


func _ready() -> void:
	_load_framewatch()
	_setup_camera_and_light()
	_setup_materials()
	_setup_ui()
	_add_objects(INITIAL_OBJECTS)


func _process(delta: float) -> void:
	if _motion_enabled:
		for index in _instances.size():
			var instance := _instances[index]
			var speed := 0.35 + float(index % 7) * 0.08
			instance.rotate_y(delta * speed)
			instance.rotate_x(delta * speed * 0.6)

	_stats_label.text = "Objects: %d / %d    |    FPS: %d    |    Frame: %.1f ms" % [
		_instances.size(),
		MAX_OBJECTS,
		Engine.get_frames_per_second(),
		delta * 1000.0
	]
	_add_button.disabled = _instances.size() >= MAX_OBJECTS


func _load_framewatch() -> void:
	_extension_resource = load("res://bin/framewatch.gdextension")
	if _extension_resource == null:
		push_error("Could not load res://bin/framewatch.gdextension. Build the Windows debug DLL first.")
		return

	var detector = ClassDB.instantiate("Framewatch")
	if detector == null:
		push_error("Framewatch was not registered by the GDExtension. Check the DLL and Godot output.")
		return
	if not detector is Node:
		push_error("The registered Framewatch class is not a Node.")
		return
	add_child(detector)


func _setup_camera_and_light() -> void:
	var camera := Camera3D.new()
	camera.projection = Camera3D.PROJECTION_ORTHOGONAL
	camera.size = 27.0
	camera.position = Vector3(0.0, 0.0, 35.0)
	add_child(camera)
	camera.make_current()

	var light := DirectionalLight3D.new()
	light.rotation_degrees = Vector3(-35.0, -25.0, 0.0)
	add_child(light)


func _setup_materials() -> void:
	_cube_mesh.size = Vector3(0.72, 0.72, 0.72)
	var colors := [
		Color(0.2, 0.72, 1.0),
		Color(0.38, 0.95, 0.58),
		Color(1.0, 0.55, 0.25),
		Color(0.82, 0.4, 1.0),
	]
	for color in colors:
		var material := StandardMaterial3D.new()
		material.albedo_color = color
		_materials.append(material)


func _setup_ui() -> void:
	var canvas := CanvasLayer.new()
	add_child(canvas)

	var panel := PanelContainer.new()
	panel.position = Vector2(16.0, 16.0)
	panel.custom_minimum_size = Vector2(445.0, 0.0)
	canvas.add_child(panel)

	var layout := VBoxContainer.new()
	panel.add_child(layout)

	var heading := Label.new()
	heading.text = "Framewatch hitch stress test"
	layout.add_child(heading)

	_stats_label = Label.new()
	layout.add_child(_stats_label)

	var instructions := Label.new()
	instructions.text = "Rotating 3D objects add per-frame CPU work and draw calls.\nWatch Godot's Output for Framewatch HITCH messages (>33.3 ms)."
	layout.add_child(instructions)

	var buttons := HBoxContainer.new()
	layout.add_child(buttons)

	_add_button = Button.new()
	_add_button.text = "Add %d objects" % OBJECTS_PER_BATCH
	_add_button.pressed.connect(_on_add_objects_pressed)
	buttons.add_child(_add_button)

	var motion_button := Button.new()
	motion_button.text = "Toggle motion"
	motion_button.pressed.connect(_on_toggle_motion_pressed)
	buttons.add_child(motion_button)


func _add_objects(amount: int) -> void:
	var count := mini(amount, MAX_OBJECTS - _instances.size())
	for _index in count:
		var index := _instances.size()
		var instance := MeshInstance3D.new()
		instance.mesh = _cube_mesh
		instance.material_override = _materials[index % _materials.size()]
		instance.cast_shadow = GeometryInstance3D.SHADOW_CASTING_SETTING_OFF

		var column := index % GRID_COLUMNS
		var row := index / GRID_COLUMNS
		instance.position = Vector3(
			(float(column) - float(GRID_COLUMNS - 1) * 0.5) * GRID_SPACING,
			(float(row) - 9.5) * GRID_SPACING,
			0.0
		)
		add_child(instance)
		_instances.append(instance)


func _on_add_objects_pressed() -> void:
	_add_objects(OBJECTS_PER_BATCH)


func _on_toggle_motion_pressed() -> void:
	_motion_enabled = not _motion_enabled
