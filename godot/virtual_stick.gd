extends Control

signal vector_changed(value: Vector2)

var value := Vector2.ZERO
var active_index := -1
var knob_radius := 34.0
var base_radius := 66.0

func _ready() -> void:
	mouse_filter = Control.MOUSE_FILTER_STOP
	queue_redraw()

func _gui_input(event: InputEvent) -> void:
	if event is InputEventScreenTouch:
		if event.pressed and active_index == -1:
			active_index = event.index
			_update_value(event.position)
			accept_event()
		elif not event.pressed and event.index == active_index:
			active_index = -1
			value = Vector2.ZERO
			vector_changed.emit(value)
			queue_redraw()
			accept_event()
	elif event is InputEventScreenDrag and event.index == active_index:
		_update_value(event.position)
		accept_event()
	elif event is InputEventMouseButton and event.button_index == MOUSE_BUTTON_LEFT:
		if event.pressed:
			active_index = 0
			_update_value(event.position)
		else:
			active_index = -1
			value = Vector2.ZERO
			vector_changed.emit(value)
			queue_redraw()
	elif event is InputEventMouseMotion and active_index == 0:
		_update_value(event.position)

func _update_value(position: Vector2) -> void:
	var center := size * 0.5
	var delta := position - center
	value = (delta / base_radius).limit_length(1.0)
	vector_changed.emit(value)
	queue_redraw()

func _draw() -> void:
	var center := size * 0.5
	draw_circle(center, base_radius, Color(0.05, 0.08, 0.13, 0.72))
	draw_arc(center, base_radius, 0.0, TAU, 64, Color(0.55, 0.82, 0.95, 0.55), 3.0)
	draw_circle(center + value * base_radius, knob_radius, Color(0.82, 0.91, 1.0, 0.88))
	draw_arc(center + value * base_radius, knob_radius, 0.0, TAU, 40, Color(1.0, 1.0, 1.0, 0.8), 2.0)
