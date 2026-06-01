#pragma once

// Envia e-mail de alerta de solo seco via SMTP (Gmail SSL).
// Retorna true se o envio foi bem-sucedido.
bool sendDryAlert(const char* fromEmail, const char* appPassword,
                  const char* toEmail, int moisturePercent);
