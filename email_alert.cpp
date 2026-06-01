#include "email_alert.h"
#include "config.h"
#include <ESP_Mail_Client.h>

bool sendDryAlert(const char* fromEmail, const char* appPassword,
                  const char* toEmail, int moisturePercent) {
    if (strlen(fromEmail) == 0 || strlen(toEmail) == 0 || strlen(appPassword) == 0) {
        Serial.println("E-mail: configuração incompleta.");
        return false;
    }

    SMTPSession smtp;
    Session_Config config;

    config.server.host_name = SMTP_HOST;
    config.server.port      = SMTP_PORT;
    config.login.email      = fromEmail;
    config.login.password   = appPassword;
    config.login.user_domain = F("127.0.0.1");
    config.time.ntp_server  = F("pool.ntp.org,time.nist.gov");
    config.time.gmt_offset  = -3;
    config.time.day_light_offset = 0;

    SMTP_Message message;
    message.sender.name    = F("Monitor de Umidade do Solo");
    message.sender.email   = fromEmail;
    message.subject        = F("⚠ Alerta: Solo Seco!");
    message.addRecipient(F("Destinatário"), toEmail);

    String body = "<h2>Alerta de Irrigação</h2>"
                  "<p>A umidade do solo está em <strong>"
                  + String(moisturePercent)
                  + "%</strong>, abaixo do limiar configurado.</p>"
                    "<p>Verifique a irrigação.</p>"
                    "<p><small>Enviado pelo Monitor de Umidade do Solo</small></p>";

    message.html.content = body;
    message.html.charSet = F("utf-8");
    message.html.transfer_encoding = Content_Transfer_Encoding::enc_7bit;

    if (!smtp.connect(&config)) {
        Serial.print("SMTP: falha na conexão — ");
        Serial.println(smtp.errorReason());
        return false;
    }

    if (!MailClient.sendMail(&smtp, &message)) {
        Serial.print("SMTP: falha no envio — ");
        Serial.println(smtp.errorReason());
        return false;
    }

    Serial.println("E-mail de alerta enviado.");
    smtp.closeSession();
    return true;
}
