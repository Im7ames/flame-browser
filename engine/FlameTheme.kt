package org.servo.servoshell

import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.compose.foundation.isSystemInDarkTheme
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.Typography
import androidx.compose.material3.darkColorScheme
import androidx.compose.material3.lightColorScheme
import androidx.compose.runtime.Composable
import androidx.compose.ui.text.font.Font
import androidx.compose.ui.text.font.FontFamily

private val googleSans = FontFamily(Font(R.font.google_sans))
private val typography = Typography().let { base ->
    Typography(
        displayLarge = base.displayLarge.copy(fontFamily = googleSans),
        displayMedium = base.displayMedium.copy(fontFamily = googleSans),
        displaySmall = base.displaySmall.copy(fontFamily = googleSans),
        headlineLarge = base.headlineLarge.copy(fontFamily = googleSans),
        headlineMedium = base.headlineMedium.copy(fontFamily = googleSans),
        headlineSmall = base.headlineSmall.copy(fontFamily = googleSans),
        titleLarge = base.titleLarge.copy(fontFamily = googleSans),
        titleMedium = base.titleMedium.copy(fontFamily = googleSans),
        titleSmall = base.titleSmall.copy(fontFamily = googleSans),
        bodyLarge = base.bodyLarge.copy(fontFamily = googleSans),
        bodyMedium = base.bodyMedium.copy(fontFamily = googleSans),
        bodySmall = base.bodySmall.copy(fontFamily = googleSans),
        labelLarge = base.labelLarge.copy(fontFamily = googleSans),
        labelMedium = base.labelMedium.copy(fontFamily = googleSans),
        labelSmall = base.labelSmall.copy(fontFamily = googleSans),
    )
}

internal fun ComponentActivity.setFlameContent(content: @Composable () -> Unit) {
    setContent {
        MaterialTheme(
            colorScheme = if (isSystemInDarkTheme()) darkColorScheme() else lightColorScheme(),
            typography = typography,
            content = content,
        )
    }
}
