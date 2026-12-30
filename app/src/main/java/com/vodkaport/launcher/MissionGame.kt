package com.vodkaport.launcher

import androidx.compose.foundation.Canvas
import androidx.compose.foundation.background
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.geometry.Size
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.drawscope.Stroke
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import kotlin.math.sqrt

private val MissionBg = Color(0xFF101A22)
private val MissionAccent = Color(0xFFFF5597)
private val MissionText = Color(0xFFF4F6FA)

@Composable
fun MissionGame(onExit: () -> Unit) {
    var stage by remember { mutableIntStateOf(0) }
    var px by remember { mutableFloatStateOf(.16f) }
    var py by remember { mutableFloatStateOf(.76f) }
    var aimed by remember { mutableStateOf(false) }
    var qte by remember { mutableIntStateOf(0) }
    var notice by remember { mutableStateOf("Найди сокамерницу и поговори с ней.") }

    val stageNames = listOf(
        "HAMLET — КАМЕРА", "HAMLET — КОРИДОР", "PAWN & LOAN — ОГРАБЛЕНИЕ",
        "PAWN & LOAN — КАССА", "УЛИЦА — ПОГОНЯ", "VICE CITY — КОФЕЙНЯ", "МИССИЯ ЗАВЕРШЕНА"
    )
    val objectives = listOf(
        "Подойди к сокамернице и нажми ВЗАИМОДЕЙСТВИЕ.",
        "Следуй за охранником к кабинету.",
        "Подойди к кассиру, наведи прицел и нажми УГРОЖАТЬ.",
        "Забери деньги у стойки.",
        "Освободись от захвата: нажми КВАДРАТ 3 раза.",
        "Доберись до отмеченной кофейни. Сюжетный арест завершит пролог.",
        "Пролог пройден. История готова продолжиться."
    )
    val target = when (stage) {
        0 -> Offset(.76f, .30f)
        1 -> Offset(.80f, .20f)
        2, 3 -> Offset(.79f, .55f)
        4 -> Offset(.86f, .18f)
        5 -> Offset(.18f, .22f)
        else -> Offset(.5f, .5f)
    }
    fun distanceToGoal(): Float {
        val dx = px - target.x
        val dy = py - target.y
        return sqrt(dx * dx + dy * dy)
    }
    fun move(dx: Float, dy: Float) {
        if (stage >= 6) return
        px = (px + dx).coerceIn(.06f, .94f)
        py = (py + dy).coerceIn(.08f, .92f)
        if (distanceToGoal() < .15f) notice = "Цель рядом. Выполни действие."
    }
    fun interact() {
        if (stage >= 6) return
        if (distanceToGoal() > .17f) {
            notice = "Подойди ближе к отмеченной цели."
            return
        }
        when (stage) {
            0 -> { stage = 1; px = .18f; py = .78f; notice = "Сокамерница ответила. Иди за охранником." }
            1 -> { stage = 2; px = .18f; py = .76f; aimed = false; notice = "Флешбэк: ограбление кредитной конторы." }
            3 -> { stage = 4; qte = 0; notice = "Посетитель схватил тебя! Быстро нажми КВАДРАТ 3 раза." }
            5 -> { stage = 6; notice = "Люсию задерживают у кофейни. ПРОЛОГ ЗАВЕРШЁН." }
        }
    }
    fun threaten() {
        if (stage != 2) { notice = "Сейчас это действие недоступно."; return }
        if (distanceToGoal() > .18f) { notice = "Подойди к стойке кассы."; return }
        if (!aimed) { notice = "Сначала нажми L2 — НАВЕСТИ."; return }
        stage = 3
        notice = "Кассир положил деньги на стойку. Забери их."
    }
    fun qtePress() {
        if (stage != 4) { notice = "Кнопка сейчас не активна."; return }
        qte += 1
        if (qte >= 3) {
            stage = 5
            px = .16f
            py = .78f
            notice = "Вырвалась! Уходи от полиции и возвращайся к кофейне."
        } else notice = "Освобождаешься… ещё ${3 - qte}!"
    }

    Column(Modifier.fillMaxSize().background(MissionBg).padding(10.dp)) {
        Row(Modifier.fillMaxWidth(), verticalAlignment = Alignment.CenterVertically) {
            Column(Modifier.weight(1f)) {
                Text("VODKA PORT 0.1  /  PROLOGUE", color = MissionAccent, fontSize = 12.sp)
                Text(stageNames[stage], color = MissionText, fontSize = 17.sp)
            }
            TextButton(onClick = onExit) { Text("ВЫХОД", color = MissionText) }
        }
        Text(objectives[stage], color = MissionText, fontSize = 12.sp)
        Spacer(Modifier.height(6.dp))
        Canvas(Modifier.fillMaxWidth().weight(1f).background(Color(0xFF23333A), RoundedCornerShape(14.dp))) {
            val w = size.width
            val h = size.height
            // Original top-down mission map: prison, storefront, alley and waterfront blocks.
            for (i in 0..5) {
                val x = w * i / 5f
                drawLine(Color(0x334DD3C5), Offset(x, 0f), Offset(x, h), 1.2f)
            }
            for (i in 0..4) {
                val y = h * i / 4f
                drawLine(Color(0x334DD3C5), Offset(0f, y), Offset(w, y), 1.2f)
            }
            when (stage) {
                0, 1 -> {
                    drawRect(Color(0xFF48515B), Offset(w*.08f,h*.12f), Size(w*.84f,h*.72f))
                    drawRect(Color(0xFF252F38), Offset(w*.13f,h*.18f), Size(w*.72f,h*.60f))
                    drawRect(Color(0xFF68727B), Offset(w*.64f,h*.12f), Size(w*.20f,h*.16f))
                    drawRect(Color(0xFF68727B), Offset(w*.12f,h*.68f), Size(w*.18f,h*.14f))
                }
                2, 3 -> {
                    drawRect(Color(0xFF4A3E38), Offset(w*.08f,h*.14f), Size(w*.84f,h*.68f))
                    drawRect(Color(0xFF9C7654), Offset(w*.59f,h*.43f), Size(w*.30f,h*.22f))
                    drawRect(Color(0xFF2C2928), Offset(w*.12f,h*.18f), Size(w*.24f,h*.18f))
                }
                else -> {
                    drawRect(Color(0xFF34464A), Offset(0f,h*.40f), Size(w,h*.18f))
                    drawRect(Color(0xFF59635B), Offset(w*.08f,h*.08f), Size(w*.28f,h*.25f))
                    drawRect(Color(0xFF59635B), Offset(w*.62f,h*.62f), Size(w*.28f,h*.24f))
                    drawRect(Color(0xFFB5A17B), Offset(w*.38f,h*.08f), Size(w*.24f,h*.18f))
                    drawLine(Color(0xFFDBD3B7), Offset(0f,h*.88f), Offset(w,h*.88f), 5f)
                }
            }
            // Goal marker and character/NPCs.
            val goal = Offset(target.x*w, target.y*h)
            drawCircle(MissionAccent.copy(alpha=.22f), w*.055f, goal)
            drawCircle(MissionAccent, w*.025f, goal, style=Stroke(width=3f))
            val npc = when (stage) {
                0 -> Offset(.72f*w,.30f*h)
                1 -> Offset(.72f*w,.20f*h)
                2,3 -> Offset(.79f*w,.55f*h)
                else -> Offset(.68f*w,.30f*h)
            }
            drawCircle(Color(0xFF55C9D8), w*.025f, npc)
            drawCircle(Color(0xFFFFD166), w*.027f, Offset(px*w,py*h))
            drawCircle(Color.White, w*.027f, Offset(px*w,py*h), style=Stroke(width=2f))
            if (stage == 4) {
                drawCircle(Color(0xFFFF4B4B).copy(alpha=.6f), w*.12f, Offset(w*.54f,h*.45f), style=Stroke(width=5f))
            }
        }
        Text(notice, color = Color(0xFFB9D7DD), fontSize = 11.sp, modifier = Modifier.padding(vertical=5.dp))
        Row(Modifier.fillMaxWidth(), horizontalArrangement = Arrangement.SpaceBetween, verticalAlignment = Alignment.CenterVertically) {
            Column(horizontalAlignment = Alignment.CenterHorizontally) {
                Row(horizontalArrangement = Arrangement.spacedBy(4.dp)) {
                    Spacer(Modifier.width(38.dp))
                    ControlKey("↑") { move(0f,-.07f) }
                    Spacer(Modifier.width(38.dp))
                }
                Row(horizontalArrangement = Arrangement.spacedBy(4.dp)) {
                    ControlKey("←") { move(-.07f,0f) }
                    ControlKey("↓") { move(0f,.07f) }
                    ControlKey("→") { move(.07f,0f) }
                }
            }
            Column(horizontalAlignment = Alignment.CenterHorizontally) {
                Row(horizontalArrangement = Arrangement.spacedBy(5.dp)) {
                    ControlKey("L2") { aimed = true; notice = "Прицел наведён." }
                    ControlKey("□") { qtePress() }
                }
                Row(horizontalArrangement = Arrangement.spacedBy(5.dp)) {
                    ControlKey("УГРОЖАТЬ") { threaten() }
                    ControlKey("ВЗАИМОДЕЙСТВИЕ") { interact() }
                }
                Text(if (stage == 4) "QTE: $qte / 3" else "ЦЕЛЬ: ${stage + 1} / 6", color = MissionAccent, fontSize = 10.sp)
            }
        }
    }
}

@Composable
private fun ControlKey(label: String, onClick: () -> Unit) {
    Button(
        onClick = onClick,
        modifier = Modifier.height(38.dp),
        contentPadding = PaddingValues(horizontal = 10.dp, vertical = 2.dp),
        shape = RoundedCornerShape(9.dp),
        colors = ButtonDefaults.buttonColors(containerColor = Color(0xFF303F50))
    ) {
        Text(label, color = MissionText, fontSize = if (label.length > 4) 9.sp else 13.sp)
    }
}
