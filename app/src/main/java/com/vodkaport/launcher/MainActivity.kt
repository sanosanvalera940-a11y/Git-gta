package com.vodkaport.launcher

import android.net.Uri
import android.content.Intent
import androidx.media3.common.MediaItem
import androidx.media3.common.PlaybackException
import androidx.media3.common.Player
import androidx.media3.datasource.RawResourceDataSource
import androidx.media3.exoplayer.ExoPlayer
import androidx.media3.ui.AspectRatioFrameLayout
import androidx.media3.ui.PlayerView
import android.os.Bundle
import android.content.pm.PackageManager
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.compose.animation.core.animateFloatAsState
import androidx.compose.animation.core.tween
import androidx.compose.foundation.background
import androidx.compose.foundation.gestures.awaitEachGesture
import androidx.compose.foundation.gestures.awaitFirstDown
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.shape.CircleShape
import androidx.compose.foundation.verticalScroll
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.alpha
import androidx.compose.ui.draw.clip
import androidx.compose.ui.graphics.Brush
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.input.pointer.pointerInput
import androidx.compose.ui.platform.LocalContext
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.unit.*
import androidx.compose.ui.viewinterop.AndroidView
import kotlinx.coroutines.delay
import kotlin.math.min
import kotlin.math.sqrt

private val Night = Color(0xFF080A15)
private val Pink = Color(0xFFFF4F9A)
private val Cyan = Color(0xFF42D9E8)
private val Panel = Color(0xCC171B2C)
private val White = Color(0xFFF4F5FA)

class MainActivity : ComponentActivity() {

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContent {
            MaterialTheme(colorScheme = darkColorScheme(primary = Pink, secondary = Cyan, background = Night, surface = Panel)) {
                VodkaApp(onLaunchGame = { launchConfiguredGame(it) })
            }
        }
    }

    private fun launchConfiguredGame(packageName: String): String {
        if (packageName.isBlank()) return "Сначала укажите package name совместимой игры в Settings."
        if (packageName == "com.vodkaport.game3d") {
            return try {
                startActivity(Intent(this, GodotGameActivity::class.java))
                "Запуск встроенной 3D-миссии."
            } catch (e: Exception) {
                "Не удалось открыть 3D-миссию: ${e.localizedMessage ?: "неизвестная ошибка"}"
            }
        }
        return try {
            val launch = packageManager.getLaunchIntentForPackage(packageName)
                ?: return "Приложение не найдено или не имеет стартового экрана."
            startActivity(launch)
            "Запуск передан Android."
        } catch (_: PackageManager.NameNotFoundException) {
            "Игровая сборка не установлена."
        } catch (e: Exception) {
            "Не удалось запустить игру: ${e.localizedMessage ?: "неизвестная ошибка"}"
        }
    }
}

@Composable
private fun VodkaApp(onLaunchGame: (String) -> String) {
    var introPlayed by remember { mutableStateOf(false) }
    var page by remember { mutableStateOf("HOME") }
    var status by remember { mutableStateOf("ГОТОВ К НАСТРОЙКЕ") }
    var gamePackage by remember { mutableStateOf("com.vodkaport.game3d") }
    var showController by remember { mutableStateOf(true) }
    var graphics by remember { mutableFloatStateOf(.65f) }
    var fps by remember { mutableFloatStateOf(60f) }
    var volume by remember { mutableFloatStateOf(.8f) }
    var controllerAlpha by remember { mutableFloatStateOf(.72f) }
    var controllerScale by remember { mutableFloatStateOf(1f) }
    val context = LocalContext.current
    val runtimeProbe = remember { VodkaAndroidBridge.inspect() }
    Box(Modifier.fillMaxSize().background(Night)) {
        if (!introPlayed) IntroPlayer { introPlayed = true }
        else {
            ViceCityBackdrop()
            when (page) {
                "SETTINGS" -> SettingsPage(gamePackage, { gamePackage = it },
                    graphics, { graphics = it }, fps, { fps = it }, volume, { volume = it },
                    showController, { showController = it }, controllerAlpha, { controllerAlpha = it },
                    controllerScale, { controllerScale = it }, { page = "HOME" })
                "ABOUT" -> AboutPage { page = "HOME" }
                "MISSION" -> { status = onLaunchGame(gamePackage); page = "HOME" }
                "GAME" -> GameDemo(showController, controllerAlpha, controllerScale,
                    { showController = !showController }, { page = "HOME" })
                else -> HomePage(status, runtimeProbe,
                    {
                        try {
                            context.startActivity(Intent(Intent.ACTION_VIEW, Uri.parse("https://www.xbox.com/remoteplay")))
                            status = "Открыт Xbox Remote Play. Войди в аккаунт и выбери свою консоль."
                        } catch (error: Exception) {
                            status = "Не удалось открыть Xbox Remote Play: ${error.localizedMessage ?: "ошибка браузера"}"
                        }
                    },
                    { page = "SETTINGS" }, { page = "ABOUT" }, { page = "GAME" },
                    { status = onLaunchGame(gamePackage) },
                    {
                        val psRemotePlayPackage = "com.playstation.remoteplay"
                        try {
                            val appIntent = context.packageManager.getLaunchIntentForPackage(psRemotePlayPackage)
                            if (appIntent != null) {
                                context.startActivity(appIntent)
                                status = "Запущен PS Remote Play. Подключись к своей PS5 с установленной GTA VI."
                            } else {
                                val storeIntent = Intent(Intent.ACTION_VIEW, Uri.parse("market://details?id=${psRemotePlayPackage}"))
                                try {
                                    context.startActivity(storeIntent)
                                    status = "Открой страницу PS Remote Play в Google Play и установи приложение."
                                } catch (_: Exception) {
                                    context.startActivity(Intent(Intent.ACTION_VIEW, Uri.parse("https://play.google.com/store/apps/details?id=${psRemotePlayPackage}")))
                                    status = "Открыта официальная страница PS Remote Play в Google Play."
                                }
                            }
                        } catch (error: Exception) {
                            status = "Не удалось открыть PS Remote Play: ${error.localizedMessage ?: "ошибка запуска"}"
                        }
                    })
            }
        }
    }
}

@Composable
private fun IntroPlayer(onFinished: () -> Unit) {
    val context = LocalContext.current
    var ready by remember { mutableStateOf(false) }
    var playbackError by remember { mutableStateOf(false) }
    var ended by remember { mutableStateOf(false) }
    var finished by remember { mutableStateOf(false) }

    val player = remember(context) {
        ExoPlayer.Builder(context).build().apply {
            repeatMode = Player.REPEAT_MODE_OFF
            volume = 1f
            val mediaItem = MediaItem.fromUri(RawResourceDataSource.buildRawResourceUri(R.raw.intro))
            setMediaItem(mediaItem)
            prepare()
        }
    }

    DisposableEffect(player) {
        val listener = object : Player.Listener {
            override fun onPlaybackStateChanged(state: Int) {
                if (state == Player.STATE_READY) ready = true
                if (state == Player.STATE_ENDED) ended = true
            }

            override fun onPlayerError(error: PlaybackException) {
                playbackError = true
            }
        }
        player.addListener(listener)
        player.playWhenReady = true
        onDispose {
            player.removeListener(listener)
            player.release()
        }
    }

    LaunchedEffect(ended) {
        if (ended && !finished) {
            delay(350)
            finished = true
            onFinished()
        }
    }

    val videoAlpha by animateFloatAsState(
        targetValue = if (ready && !ended && !playbackError) 1f else 0f,
        animationSpec = tween(durationMillis = 650),
        label = "introFade"
    )

    Box(Modifier.fillMaxSize().background(Color.Black), contentAlignment = Alignment.Center) {
        if (!playbackError && !finished) {
            AndroidView(
                modifier = Modifier.fillMaxSize().alpha(videoAlpha),
                factory = { viewContext ->
                    PlayerView(viewContext).apply {
                        useController = false
                        resizeMode = AspectRatioFrameLayout.RESIZE_MODE_FIT
                        setShutterBackgroundColor(android.graphics.Color.BLACK)
                        this.player = player
                    }
                },
                update = { it.player = player }
            )
            TextButton(
                onClick = {
                    if (!finished) {
                        finished = true
                        player.stop()
                        onFinished()
                    }
                },
                modifier = Modifier.align(Alignment.TopEnd).padding(12.dp)
            ) {
                Text("ПРОПУСТИТЬ  ›", color = White, fontWeight = FontWeight.Bold)
            }
        } else if (playbackError && !finished) {
            Column(
                Modifier.fillMaxWidth().padding(28.dp),
                horizontalAlignment = Alignment.CenterHorizontally
            ) {
                Text("VODKA PORT", color = Pink, fontSize = 30.sp, fontWeight = FontWeight.Black)
                Spacer(Modifier.height(12.dp))
                Text(
                    "Не удалось открыть локальную заставку. Главное меню доступно без зависания на чёрном экране.",
                    color = White, fontSize = 14.sp
                )
                Spacer(Modifier.height(18.dp))
                Button(onClick = { finished = true; onFinished() }) {
                    Text("ПЕРЕЙТИ В МЕНЮ")
                }
            }
        }
    }
}

@Composable
private fun ViceCityBackdrop() {
    Box(Modifier.fillMaxSize().background(Brush.verticalGradient(listOf(Color(0xFF17213A), Color(0xFF321B43), Night)))) {
        Box(Modifier.fillMaxWidth().height(220.dp).align(Alignment.BottomCenter)
            .background(Brush.verticalGradient(listOf(Color.Transparent, Color(0xAAFF4E9B)))))
        Text("V I C E   C I T Y", Modifier.align(Alignment.BottomCenter).padding(bottom = 34.dp),
            color = Color(0x22FFFFFF), fontSize = 32.sp, fontWeight = FontWeight.Black)
        Box(Modifier.fillMaxWidth().height(2.dp).align(Alignment.BottomCenter)
            .background(Brush.horizontalGradient(listOf(Color.Transparent, Pink, Cyan, Color.Transparent))))
    }
}

@Composable
private fun HomePage(status: String, runtimeProbe: VodkaAndroidBridge.Probe, onPlay: () -> Unit, onSettings: () -> Unit, onAbout: () -> Unit, onDemo: () -> Unit, onMission: () -> Unit, onRemotePlay: () -> Unit) {
    Column(Modifier.fillMaxSize().statusBarsPadding().navigationBarsPadding().padding(horizontal = 28.dp),
        horizontalAlignment = Alignment.CenterHorizontally, verticalArrangement = Arrangement.Center) {
        Text("VODKA", color = White, fontSize = 48.sp, fontWeight = FontWeight.Black, letterSpacing = 5.sp)
        Text("PORT", color = Pink, fontSize = 42.sp, fontWeight = FontWeight.Black, letterSpacing = 12.sp)
        Text("ANDROID GAME LAUNCHER  •  v0.1", color = Cyan, fontSize = 11.sp, letterSpacing = 2.sp)
        Spacer(Modifier.height(38.dp))
        MenuButton("PLAY GTA VI", "Открыть оригинальную игру через Xbox Remote Play", onPlay, true)
        MenuButton("3D PROTOTYPE DEMO", "Самостоятельная тестовая сцена — не GTA VI", onDemo)
        MenuButton("PLAY STORY CAMPAIGN", "Игровой пролог и глава NEON RUN — независимая история VODKA PORT", onMission)
        MenuButton("PLAY GTA VI • PS5 REMOTE PLAY", "Запустить PS Remote Play или установить из Google Play", onRemotePlay)
        MenuButton("SETTINGS", "Настройки лаунчера и видео", onSettings)
        MenuButton("ABOUT", "Информация о проекте", onAbout)
        Spacer(Modifier.height(18.dp))
        Text(status, color = White.copy(alpha = .7f), fontSize = 11.sp)
        Spacer(Modifier.height(8.dp))
        Text(
            "ANDROID BRIDGE: ${if (runtimeProbe.bridgeLoaded) "OK" else "MISSING"}  •  ${runtimeProbe.abi}  •  VULKAN: ${if (runtimeProbe.vulkanAvailable) runtimeProbe.vulkanApi ?: "OK" else "UNAVAILABLE"}",
            color = Cyan, fontSize = 10.sp
        )
        Text(
            runtimeProbe.gpuName ?: "Vodka Continued Android runtime: NOT PORTED",
            color = White.copy(alpha = .55f), fontSize = 10.sp
        )
    }
}

@Composable
private fun MenuButton(title: String, subtitle: String, onClick: () -> Unit, primary: Boolean = false) {
    Button(onClick = onClick, modifier = Modifier.fillMaxWidth().padding(vertical = 5.dp),
        colors = ButtonDefaults.buttonColors(containerColor = if (primary) Pink else Color(0xCC222A40))) {
        Column(Modifier.fillMaxWidth().padding(vertical = 5.dp), horizontalAlignment = Alignment.CenterHorizontally) {
            Text(title, fontWeight = FontWeight.Black, letterSpacing = 2.sp)
            Text(subtitle, fontSize = 10.sp, color = White.copy(alpha = .7f))
        }
    }
}

@Composable
private fun SettingsPage(
    gamePackage: String, onPackageChange: (String) -> Unit,
    graphics: Float, onGraphics: (Float) -> Unit, fps: Float, onFps: (Float) -> Unit,
    volume: Float, onVolume: (Float) -> Unit, showController: Boolean, onShowController: (Boolean) -> Unit,
    alpha: Float, onAlpha: (Float) -> Unit, scale: Float, onScale: (Float) -> Unit, onBack: () -> Unit
) {
    Column(Modifier.fillMaxSize().statusBarsPadding().navigationBarsPadding().padding(22.dp)
        .verticalScroll(androidx.compose.foundation.rememberScrollState())) {
        Text("SETTINGS", color = Pink, fontSize = 26.sp, fontWeight = FontWeight.Black)
        Spacer(Modifier.height(12.dp))
        Text("Package name (com.vodkaport.game3d — встроенная 3D-миссия)", color = White, fontSize = 13.sp)
        OutlinedTextField(gamePackage, onPackageChange, Modifier.fillMaxWidth(),
            placeholder = { Text("например: com.example.game") }, singleLine = true)
        Spacer(Modifier.height(12.dp))
        Text("Заставка воспроизводится локально через Media3 ExoPlayer из app/src/main/res/raw/intro.mp4.", color = White.copy(alpha = .65f), fontSize = 12.sp)
        Spacer(Modifier.height(18.dp))
        SettingSlider("Качество графики (для интегрированной игры)", graphics, onGraphics, "ЭКО", "УЛЬТРА")
        SettingSlider("Целевой FPS (настройка-подсказка)", fps, onFps, "30", "120", 30f, 120f)
        SettingSlider("Громкость заставки", volume, onVolume, "0%", "100%")
        HorizontalDivider(color = White.copy(alpha = .15f))
        Row(verticalAlignment = Alignment.CenterVertically) {
            Text("Показывать экранный контроллер", color = White, modifier = Modifier.weight(1f))
            Switch(checked = showController, onCheckedChange = onShowController)
        }
        SettingSlider("Прозрачность контроллера", alpha, onAlpha, "20%", "100%")
        SettingSlider("Размер контроллера", scale, onScale, "70%", "140%", .7f, 1.4f)
        Text("Разрешение и FPS задаются самой подключённой игрой; лаунчер не может навязать их стороннему приложению.",
            color = White.copy(alpha = .55f), fontSize = 11.sp)
        Spacer(Modifier.height(20.dp))
        OutlinedButton(onClick = onBack, modifier = Modifier.fillMaxWidth()) { Text("НАЗАД") }
    }
}

@Composable
private fun SettingSlider(label: String, value: Float, onValue: (Float) -> Unit,
    left: String, right: String, min: Float = 0f, max: Float = 1f) {
    Column(Modifier.padding(vertical = 8.dp)) {
        Text(label, color = White, fontSize = 13.sp)
        Slider(value = value.coerceIn(min, max), onValueChange = onValue, valueRange = min..max)
        Row(Modifier.fillMaxWidth(), horizontalArrangement = Arrangement.SpaceBetween) {
            Text(left, color = White.copy(alpha = .5f), fontSize = 10.sp)
            Text(right, color = White.copy(alpha = .5f), fontSize = 10.sp)
        }
    }
}

@Composable
private fun AboutPage(onBack: () -> Unit) {
    Column(Modifier.fillMaxSize().padding(28.dp), verticalArrangement = Arrangement.Center) {
        Text("ABOUT VODKA PORT", color = Pink, fontSize = 24.sp, fontWeight = FontWeight.Black)
        Spacer(Modifier.height(14.dp))
        Text("VODKA PORT 0.1 — Android-лаунчер для управления совместимыми игровыми сборками. Это независимый проект, не связанный с Rockstar Games и не являющийся портом GTA VI.", color = White, fontSize = 15.sp)
        Spacer(Modifier.height(12.dp))
        Text("Оригинальную GTA VI можно транслировать на Android с собственной Xbox Series X|S через официальный Xbox Remote Play. Нужны консоль с установленной игрой, Microsoft-аккаунт, включённые Remote Features и стабильное соединение. Это поток с консоли, а не локальный Android-порт.", color = White.copy(alpha = .65f), fontSize = 13.sp)
        Spacer(Modifier.height(24.dp))
        OutlinedButton(onClick = onBack) { Text("НАЗАД") }
    }
}

@Composable
private fun GameDemo(visible: Boolean, alpha: Float, scale: Float, onToggle: () -> Unit, onBack: () -> Unit) {
    var lastInput by remember { mutableStateOf("Ожидание ввода") }
    val sink = remember { DemoGameInputSink { lastInput = it } }
    Box(Modifier.fillMaxSize().background(Color(0xFF101727))) {
        Column(Modifier.align(Alignment.TopCenter).padding(16.dp), horizontalAlignment = Alignment.CenterHorizontally) {
            Text("CONTROLLER TEST", color = Cyan, fontWeight = FontWeight.Bold)
            Text(lastInput, color = White, fontSize = 11.sp)
        }
        if (visible) DualSenseOverlay(sink, alpha, scale, Modifier.fillMaxSize())
        Row(Modifier.align(Alignment.BottomCenter).padding(14.dp), horizontalArrangement = Arrangement.spacedBy(12.dp)) {
            OutlinedButton(onClick = onToggle) { Text(if (visible) "СКРЫТЬ PAD" else "ПОКАЗАТЬ PAD") }
            OutlinedButton(onClick = onBack) { Text("НАЗАД") }
        }
    }
}

interface GameInputSink {
    fun button(name: String, pressed: Boolean)
    fun axis(name: String, x: Float, y: Float)
}
private class DemoGameInputSink(private val report: (String) -> Unit) : GameInputSink {
    override fun button(name: String, pressed: Boolean) { report("$name ${if (pressed) "DOWN" else "UP"}") }
    override fun axis(name: String, x: Float, y: Float) { report("$name  x=${"%.2f".format(x)}  y=${"%.2f".format(y)}") }
}

@Composable
private fun DualSenseOverlay(sink: GameInputSink, alpha: Float, scale: Float, modifier: Modifier = Modifier) {
    BoxWithConstraints(modifier) {
        val buttonSize = (52 * scale).dp
        val stickSize = (116 * scale).dp
        Row(Modifier.align(Alignment.TopCenter).fillMaxWidth().padding(horizontal = 18.dp, vertical = 12.dp),
            horizontalArrangement = Arrangement.SpaceBetween) {
            Row(horizontalArrangement = Arrangement.spacedBy(8.dp)) { PadButton("L1", sink, alpha); PadButton("L2", sink, alpha) }
            Row(horizontalArrangement = Arrangement.spacedBy(8.dp)) { PadButton("R2", sink, alpha); PadButton("R1", sink, alpha) }
        }
        Joystick("L3", sink, alpha, stickSize, Modifier.align(Alignment.BottomStart).padding(start = 20.dp, bottom = 68.dp))
        Column(Modifier.align(Alignment.CenterStart).padding(start = 24.dp), horizontalAlignment = Alignment.CenterHorizontally) {
            PadButton("↑", sink, alpha, buttonSize)
            Row(horizontalArrangement = Arrangement.spacedBy(4.dp)) {
                PadButton("←", sink, alpha, buttonSize); PadButton("↓", sink, alpha, buttonSize); PadButton("→", sink, alpha, buttonSize)
            }
        }
        Box(Modifier.align(Alignment.CenterEnd).padding(end = 28.dp).size(150.dp)) {
            PadButton("△", sink, alpha, buttonSize, Modifier.align(Alignment.TopCenter))
            PadButton("□", sink, alpha, buttonSize, Modifier.align(Alignment.CenterStart))
            PadButton("○", sink, alpha, buttonSize, Modifier.align(Alignment.CenterEnd))
            PadButton("×", sink, alpha, buttonSize, Modifier.align(Alignment.BottomCenter))
        }
        Joystick("R3", sink, alpha, stickSize, Modifier.align(Alignment.BottomEnd).padding(end = 20.dp, bottom = 68.dp))
        Row(Modifier.align(Alignment.BottomCenter).padding(bottom = 18.dp), horizontalArrangement = Arrangement.spacedBy(14.dp)) {
            PadButton("SHARE", sink, alpha, 42.dp); PadButton("OPTIONS", sink, alpha, 42.dp)
        }
    }
}

@Composable
private fun PadButton(label: String, sink: GameInputSink, alpha: Float, size: Dp = 46.dp, modifier: Modifier = Modifier) {
    var down by remember { mutableStateOf(false) }
    val buttonScale by animateFloatAsState(if (down) .9f else 1f, label = "padPress")
    Box(modifier.size(size * buttonScale).alpha(alpha).clip(CircleShape)
        .background(if (down) Color(0xFF3D9EBA).copy(alpha = .8f) else Color(0xFF252B39).copy(alpha = .88f))
        .pointerInput(label) {
            awaitEachGesture {
                val first = awaitFirstDown(requireUnconsumed = false)
                down = true; sink.button(label, true); first.consume()
                do { val event = awaitPointerEvent() } while (event.changes.any { it.pressed })
                down = false; sink.button(label, false)
            }
        }, contentAlignment = Alignment.Center) {
        Text(label, color = White, fontWeight = FontWeight.Bold, fontSize = if (label.length > 2) 9.sp else 19.sp)
    }
}

@Composable
private fun Joystick(name: String, sink: GameInputSink, alpha: Float, size: Dp, modifier: Modifier = Modifier) {
    var point by remember { mutableStateOf(androidx.compose.ui.geometry.Offset.Zero) }
    Box(modifier.size(size).alpha(alpha).clip(CircleShape).background(Color(0x99242A39))
        .pointerInput(name) {
            awaitEachGesture {
                val down = awaitFirstDown(requireUnconsumed = false)
                val center = androidx.compose.ui.geometry.Offset(this.size.width / 2f, this.size.height / 2f)
                val radius = this.size.width * .34f
                fun send(pos: androidx.compose.ui.geometry.Offset) {
                    val dx = pos.x - center.x; val dy = pos.y - center.y
                    val length = sqrt(dx * dx + dy * dy).coerceAtLeast(1f)
                    val factor = min(1f, radius / length)
                    val x = (dx * factor / radius).coerceIn(-1f, 1f)
                    val y = (dy * factor / radius).coerceIn(-1f, 1f)
                    point = androidx.compose.ui.geometry.Offset(x, y)
                    sink.axis(name, x, -y)
                }
                send(down.position)
                do {
                    val event = awaitPointerEvent()
                    event.changes.filter { it.pressed }.forEach { send(it.position) }
                } while (event.changes.any { it.pressed })
                point = androidx.compose.ui.geometry.Offset.Zero; sink.axis(name, 0f, 0f)
            }
        }, contentAlignment = Alignment.Center) {
        Box(Modifier.fillMaxSize(.78f).clip(CircleShape).background(Color(0x553C465B)))
        Box(Modifier.offset(x = (point.x * 22).dp, y = (point.y * 22).dp).size(size * .36f)
            .clip(CircleShape).background(Color(0xFFB9C4D5)))
        Text(name, Modifier.align(Alignment.BottomCenter).padding(bottom = 4.dp), color = White.copy(alpha = .7f), fontSize = 8.sp)
    }
}