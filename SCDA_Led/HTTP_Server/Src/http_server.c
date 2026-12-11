/*
 * http_server_example.c
 *
 *  Created on: Nov 15, 2025
 *      Author: controllerstech
 */

#include <http_server.h>
#include "main.h"
#include "wizchip_conf.h"
#include "socket.h"
#include "httpServer/httpServer.h"
#include "httpServer/httpParser.h"
#include "httpServer/httpUtil.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <ctype.h>

#include "parsers.h"
#include "MUX_74HC4051.h"



uint8_t sockList[] = HTTP_SOCK_LIST;

uint8_t http_rx_buf[HTTP_SIZE_RX_BUF];
uint8_t http_tx_buf[HTTP_SIZE_TX_BUF];
//
extern wiz_NetInfo netInfo;
extern _NetSettings NetSettings;
extern _State_mode State_mode;
extern _State_led State_led[SOCKET_COUNT];
extern uint16_t BUF_DMA[ARRAY_LEN];

const char http_page[] =
"<!DOCTYPE html>\n"
"<html lang='ru'>\n"
"<head>\n"
"<meta charset='UTF-8'>\n"
"<meta name='viewport' content='width=device-width,initial-scale=1'>\n"
"<title>Control LED | Industrial Control</title>\n"
"<style>\n"
"*{margin:0;padding:0;box-sizing:border-box;}\n"
":root{\n"
"--bg:#0f1115;\n"
"--card:#1a1d24;\n"
"--border:#2a2e38;\n"
"--text:#e8eaed;\n"
"--muted:#9aa0a6;\n"
"--accent:#00b4d8;\n"
"--green:#22c55e;\n"
"--yellow:#eab308;\n"
"--red:#ef4444;\n"
"}\n"
"body{\n"
"background:var(--bg);\n"
"font-family:-apple-system,BlinkMacSystemFont,'Segoe UI',Roboto,Helvetica,Arial,sans-serif;\n"
"color:var(--text);\n"
"min-height:100vh;\n"
"display:flex;\n"
"flex-direction:column;\n"
"}\n"
"/* ===== LOGIN ===== */\n"
"#loginScreen{\n"
"position:fixed;\n"
"inset:0;\n"
"background:var(--bg);\n"
"display:flex;\n"
"align-items:center;\n"
"justify-content:center;\n"
"z-index:200;\n"
"}\n"
"#loginScreen.hidden{display:none;}\n"
".login-card{\n"
"background:var(--card);\n"
"border:1px solid var(--border);\n"
"border-radius:16px;\n"
"padding:36px 32px;\n"
"width:100%;\n"
"max-width:360px;\n"
"box-shadow:0 8px 32px rgba(0,0,0,0.4);\n"
"}\n"
".login-card h1{\n"
"font-size:22px;\n"
"font-weight:600;\n"
"text-align:center;\n"
"margin-bottom:8px;\n"
"}\n"
".login-card .subtitle{\n"
"text-align:center;\n"
"color:var(--muted);\n"
"font-size:14px;\n"
"margin-bottom:28px;\n"
"}\n"
".login-card label{\n"
"display:block;\n"
"font-size:13px;\n"
"color:var(--muted);\n"
"margin-bottom:6px;\n"
"}\n"
".login-card input{\n"
"width:100%;\n"
"padding:12px 14px;\n"
"border-radius:8px;\n"
"border:1px solid var(--border);\n"
"background:#0f1115;\n"
"color:var(--text);\n"
"font-size:15px;\n"
"outline:none;\n"
"margin-bottom:18px;\n"
"transition:border .2s;\n"
"}\n"
".login-card input:focus{border-color:var(--accent);}\n"
".login-btn{\n"
"width:100%;\n"
"padding:13px;\n"
"border:none;\n"
"border-radius:10px;\n"
"background:var(--accent);\n"
"color:#fff;\n"
"font-weight:600;\n"
"font-size:15px;\n"
"cursor:pointer;\n"
"transition:background .2s;\n"
"}\n"
".login-btn:hover{background:#0096c7;}\n"
".login-error{\n"
"color:var(--red);\n"
"font-size:13px;\n"
"text-align:center;\n"
"margin-top:14px;\n"
"min-height:18px;\n"
"}\n"
"/* ===== MAIN ===== */\n"
"#mainContent{display:none;}\n"
"#mainContent.visible{display:flex;flex-direction:column;min-height:100vh;}\n"
".header{\n"
"height:64px;\n"
"display:flex;\n"
"align-items:center;\n"
"justify-content:space-between;\n"
"padding:0 24px;\n"
"background:var(--card);\n"
"border-bottom:1px solid var(--border);\n"
"}\n"
".title{font-size:20px;font-weight:600;letter-spacing:-0.3px;}\n"
".statusArea{\n"
"display:flex;\n"
"align-items:center;\n"
"gap:14px;\n"
"font-size:14px;\n"
"color:var(--muted);\n"
"}\n"
"#online{\n"
"width:12px;height:12px;border-radius:50%;\n"
"background:var(--red);\n"
"box-shadow:0 0 0 3px rgba(239,68,68,0.25);\n"
"transition:all .3s;\n"
"}\n"
"#online.online{\n"
"background:var(--green);\n"
"box-shadow:0 0 0 3px rgba(34,197,94,0.25);\n"
"}\n"
".logout-btn{\n"
"background:transparent;\n"
"border:1px solid var(--border);\n"
"color:var(--muted);\n"
"padding:6px 12px;\n"
"border-radius:6px;\n"
"font-size:13px;\n"
"cursor:pointer;\n"
"transition:all .2s;\n"
"}\n"
".logout-btn:hover{border-color:var(--red);color:var(--red);}\n"
".container{\n"
"max-width:560px;width:100%;margin:32px auto;padding:0 16px;flex:1;\n"
"}\n"
".card{\n"
"background:var(--card);\n"
"border:1px solid var(--border);\n"
"border-radius:16px;\n"
"padding:28px;\n"
"box-shadow:0 4px 24px rgba(0,0,0,0.25);\n"
"}\n"
".card h2{font-size:18px;font-weight:600;margin-bottom:24px;text-align:center;}\n"
".row{\n"
"display:flex;justify-content:space-between;align-items:center;\n"
"padding:12px 0;border-bottom:1px solid var(--border);\n"
"}\n"
".row:last-of-type{border-bottom:none;}\n"
".row span:first-child{color:var(--muted);font-size:14px;}\n"
".value{color:var(--accent);font-weight:600;font-family:monospace;font-size:14px;}\n"
"input[type=text]{\n"
"width:200px;padding:10px 14px;border-radius:8px;\n"
"border:1px solid var(--border);background:#0f1115;color:var(--text);\n"
"font-size:14px;outline:none;transition:border .2s;\n"
"}\n"
"input[type=text]:focus{border-color:var(--accent);}\n"
".switch{position:relative;width:44px;height:24px;}\n"
".switch input{opacity:0;width:0;height:0;}\n"
".slider{\n"
"position:absolute;cursor:pointer;top:0;left:0;right:0;bottom:0;\n"
"background:#3a3f4b;border-radius:24px;transition:.3s;\n"
"}\n"
".slider:before{\n"
"position:absolute;content:'';height:18px;width:18px;\n"
"left:3px;bottom:3px;background:white;border-radius:50%;transition:.3s;\n"
"}\n"
"input:checked + .slider{background:var(--green);}\n"
"input:checked + .slider:before{transform:translateX(20px);}\n"
".buttons{display:flex;gap:10px;margin-top:28px;}\n"
".btn{\n"
"flex:1;padding:12px 0;border:none;border-radius:10px;\n"
"cursor:pointer;font-weight:600;font-size:14px;transition:all .2s;color:white;\n"
"}\n"
".btn:active{transform:scale(0.97);}\n"
".green{background:var(--green);}\n"
".green:hover{background:#16a34a;}\n"
".yellow{background:var(--yellow);color:#1a1a1a;}\n"
".yellow:hover{background:#ca8a04;}\n"
".red{background:var(--red);}\n"
".red:hover{background:#dc2626;}\n"
".footer{\n"
"display:flex;justify-content:center;flex-wrap:wrap;gap:24px;\n"
"padding:16px;background:var(--card);border-top:1px solid var(--border);\n"
"font-size:13px;color:var(--muted);\n"
"}\n"
".footer span{color:var(--text);font-weight:600;}\n"
"#spinner{\n"
"display:none;position:fixed;inset:0;background:rgba(15,17,21,0.7);z-index:100;\n"
"}\n"
"#spinner:after{\n"
"content:'';position:absolute;left:50%;top:50%;\n"
"width:48px;height:48px;margin:-24px 0 0 -24px;\n"
"border:4px solid var(--border);border-top-color:var(--accent);\n"
"border-radius:50%;animation:spin .8s linear infinite;\n"
"}\n"
"@keyframes spin{to{transform:rotate(360deg);}}\n"
"@media(max-width:480px){\n"
".buttons{flex-direction:column;}\n"
"input[type=text]{width:160px;}\n"
"}\n"
"\n"
"/* ===== INDUSTRIAL CONTROL REDESIGN ===== */\n"
":root{--bg:#0a0f14;--card:#111922;--border:#293642;--text:#edf3f7;--muted:#91a2af;--accent:#f5a623;--green:#31c878;--yellow:#f5a623;--red:#ff5c61;}\n"
"body{background:radial-gradient(ellipse at 50% 0%,#172431 0%,#0a0f14 62%);letter-spacing:.15px;}\n"
"#loginScreen{overflow:auto;padding:24px;background:linear-gradient(135deg,rgba(245,166,35,.045) 1px,transparent 1px),linear-gradient(45deg,rgba(245,166,35,.035) 1px,transparent 1px),#0a0f14;background-size:32px 32px;}\n"
".login-card{position:relative;max-width:420px;padding:38px 36px 32px;border-radius:4px;background:linear-gradient(145deg,#151f29,#0f171f);border:1px solid #344453;border-top:3px solid var(--accent);box-shadow:0 24px 70px rgba(0,0,0,.55);}\n"
".login-card:before{content:' ';position:absolute;top:15px;right:15px;width:7px;height:7px;background:var(--green);box-shadow:0 0 12px rgba(49,200,120,.55);}\n"
".brand-mark{width:54px;height:54px;display:flex;align-items:center;justify-content:center;margin:0 auto 22px;border:1px solid #506170;color:var(--accent);font-size:21px;font-weight:800;letter-spacing:-1px;}\n"
".brand-mark span{color:var(--green);margin-left:2px;}\n"
".login-card h1{font-size:21px;letter-spacing:2.5px;font-weight:750;margin-bottom:10px;}\n"
".login-card .subtitle{font-size:10px;letter-spacing:1.8px;line-height:1.8;margin-bottom:20px;color:#a6b5c0;}\n"
".login-system{display:flex;align-items:center;justify-content:center;gap:9px;padding:11px 8px;margin-bottom:27px;background:#0b1218;border:1px solid #263541;color:#8294a1;font:10px/1.5 monospace;letter-spacing:.6px;}\n"
".system-dot{width:6px;height:6px;flex:0 0 6px;border-radius:50%;background:var(--green);box-shadow:0 0 8px rgba(49,200,120,.6);}\n"
".login-card label{font-size:11px;text-transform:uppercase;letter-spacing:1.2px;color:#b4c1ca;margin-bottom:9px;}\n"
".login-card input{height:47px;padding:0 14px;border-radius:3px;border:1px solid #344451;background:#0a1117;font-size:14px;margin-bottom:22px;}\n"
".login-card input:focus{border-color:var(--accent);box-shadow:0 0 0 2px rgba(245,166,35,.10);}\n"
".login-card input::placeholder{color:#5f707d;}\n"
".login-btn{min-height:48px;border-radius:3px;background:var(--accent);color:#10151a;font-size:12px;font-weight:800;letter-spacing:1.4px;}\n"
".login-btn:hover{background:#ffc04d;}.login-btn:disabled{opacity:.65;cursor:wait;}\n"
".login-error{font-size:12px;line-height:1.5;margin-top:14px;color:#ff7378;}\n"
".login-error.checking{color:var(--accent);}\n"
".header{height:68px;background:#101820;border-bottom:1px solid #344451;border-left:4px solid var(--accent);}\n"
".title{font-size:17px;letter-spacing:1.4px;text-transform:uppercase;}\n"
".container{max-width:760px;margin:36px auto;}\n"
".card{background:linear-gradient(145deg,#151f29,#10171e);border:1px solid #30404d;border-radius:4px;box-shadow:0 12px 36px rgba(0,0,0,.25);}\n"
".card h2{text-align:left;text-transform:uppercase;letter-spacing:1.4px;font-size:15px;padding-bottom:17px;border-bottom:1px solid #2a3945;}\n"
".row{gap:16px;padding:15px 0;border-bottom:1px solid rgba(63,81,95,.48);}\n"
".row span:first-child{font-size:12px;letter-spacing:.3px;}\n"
".value{color:#f6b844;font-size:13px;}\n"
"input[type=text]{border-radius:3px;border-color:#344451;background:#0a1117;}\n"
"input[type=text]:focus{border-color:var(--accent);}\n"
".slider{border-radius:3px;}.slider:before{border-radius:2px;}\n"
".buttons{gap:8px;}.btn{border-radius:3px;letter-spacing:1px;font-size:12px;min-height:43px;}\n"
".green{background:#248e5b;}.green:hover{background:#2ca96b;}\n"
".yellow{background:#f5a623;}.yellow:hover{background:#ffc04d;}\n"
".red{background:#bd3940;}.red:hover{background:#df454d;}\n"
".footer{background:#101820;border-top:1px solid #344451;font:11px monospace;letter-spacing:.4px;}\n"
"#spinner{background:rgba(5,9,13,.78);backdrop-filter:blur(3px);}\n"
"@media(max-width:480px){.login-card{padding:32px 23px 26px;}.header{padding:0 14px;}.statusArea{gap:8px;font-size:11px;}.container{margin:20px auto;}.card{padding:20px 17px;}.row{align-items:flex-start;}.row span:first-child{max-width:46%;}.row input[type=text]{width:54%;min-width:0;}}\n"
"\n"
"\n"
"/* ===== LED CONTROL ===== */\n"
".tabs{display:flex;gap:6px;margin-bottom:16px;border-bottom:1px solid var(--border);}\n"
".tab{flex:1;background:#101820;border:1px solid var(--border);border-bottom:2px solid transparent;color:var(--muted);padding:14px 8px;cursor:pointer;font-size:12px;font-weight:700;letter-spacing:.8px;}\n"
".tab.active{color:var(--accent);border-bottom-color:var(--accent);background:#1b2731;}\n"
"[hidden]{display:none!important;}\n"
".mode-top{display:flex;justify-content:space-between;align-items:center;gap:10px;margin-bottom:16px;}\n"
".mode-top h2{flex:1;margin:0;}\n"
".small-btn{background:transparent;color:var(--accent);border:1px solid #465563;padding:9px 12px;border-radius:3px;cursor:pointer;font-size:12px;}\n"
".mode-state{display:flex;flex-wrap:wrap;gap:10px;justify-content:space-between;background:#0a1117;border:1px solid var(--border);padding:12px;margin-bottom:16px;font:12px/1.6 monospace;color:var(--muted);}\n"
".mode-state strong{color:var(--accent);}\n"
"#ledPanel select{min-width:0;background:#0a1117;color:var(--text);border:1px solid #344451;border-radius:3px;padding:10px;font-size:13px;}\n"
"#ledMode{width:53%;}\n"
".mode-help{font-size:12px;color:var(--muted);line-height:1.55;margin:9px 0 15px;}\n"
".indication-table{width:100%;border-collapse:collapse;table-layout:fixed;margin:14px 0;}\n"
".indication-table th,.indication-table td{text-align:left;padding:10px 6px;border-bottom:1px solid var(--border);font-size:12px;overflow-wrap:anywhere;}\n"
".indication-table th{color:var(--muted);font-weight:500;}\n"
".indication-table th:first-child{width:44%;}\n"
".indication-table th:nth-child(2){width:20%;}\n"
".indication-table select{width:100%;}\n"
".indication-table input[type=color]{width:48px;max-width:100%;height:34px;background:#0a1117;border:1px solid #344451;border-radius:3px;padding:3px;cursor:pointer;}\n"
".seq-field{display:block;color:var(--muted);font-size:12px;margin:17px 0 8px;}\n"
"#ledSequence{width:100%;min-height:84px;resize:vertical;padding:12px;background:#0a1117;color:var(--text);border:1px solid #344451;border-radius:3px;font:14px/1.5 monospace;}\n"
"#ledSequence:focus,#ledPanel select:focus{outline:1px solid var(--accent);}\n"
"#ledSequence:disabled,#ledPanel input:disabled{opacity:.5;}\n"
"#modeMessage{min-height:20px;margin-top:14px;font-size:13px;color:var(--muted);line-height:1.5;overflow-wrap:anywhere;}\n"
"#modeMessage.error{color:var(--red);}#modeMessage.success{color:var(--green);}\n"
"@media(max-width:480px){.indication-table th,.indication-table td{padding:9px 3px;font-size:11px;}.indication-table th:first-child{width:39%;}.indication-table th:nth-child(2){width:22%;}.indication-table select{font-size:11px;padding:8px 3px;}.mode-top h2{font-size:13px;}}\n"
"\n"
"/* ===== SOCKET MONITOR ===== */\n"
".monitor-top{display:flex;justify-content:space-between;align-items:center;gap:12px;margin-bottom:12px;flex-wrap:wrap;}\n"
".monitor-top h2{border:0;padding:0;margin:0;}\n"
"#monitorLink{font:11px monospace;color:var(--muted);}\n"
"#monitorLink.live{color:var(--green);}#monitorLink.lost{color:var(--red);}\n"
".monitor-summary{display:flex;flex-wrap:wrap;gap:10px 20px;font-size:12px;color:var(--muted);padding:12px 0;border-top:1px solid var(--border);}\n"
".monitor-summary strong{color:var(--text);font-family:monospace;}\n"
".socket-board{background:#0b1219;border:1px solid #344451;padding:14px 6px;border-radius:4px;display:grid;gap:10px;}\n"
".socket-row{display:flex;justify-content:center;gap:clamp(2px,1vw,8px);padding:6px 0;}\n"
".socket-row:nth-child(4){border-bottom:1px solid #30404d;padding-bottom:16px;}\n"
".socket-unit{width:calc((100% - 80px)/11);min-width:0;max-width:56px;display:flex;flex-direction:column;align-items:center;gap:6px;}\n"
".socket-lamp{width:clamp(10px,2.4vw,16px);height:clamp(10px,2.4vw,16px);border:1px solid #4b5964;border-radius:50%;background:#151e27;}\n"
".socket-lamp.flash-mark{outline:1px dashed #8294a1;outline-offset:3px;}\n"
"/* D-Sub front-view icon, shared by all sockets. */\n"
".socket-jack{width:100%;aspect-ratio:64/35;display:block;color:#a6b6c4;}\n"
".socket-jack svg{display:block;width:100%;height:100%;overflow:visible;}\n"
".socket-jack .ds-flange{fill:#637584;stroke:#9caebb;stroke-width:1;}\n"
".socket-jack .ds-shell{fill:#bac6ce;stroke:#e0e7eb;stroke-width:1;}\n"
".socket-jack .ds-insert{fill:#24333f;stroke:#748896;stroke-width:1;}\n"
".socket-jack .ds-pin{fill:#09121a;stroke:#d2b37a;stroke-width:.7;}\n"
".socket-jack .ds-screw{fill:#2b3843;stroke:#d2dde4;stroke-width:.9;}\n"
".socket-jack.closed .ds-shell{fill:#24774f;stroke:var(--green);stroke-width:2;}\n"
".socket-jack.closed .ds-insert{fill:#183c2e;stroke:#31c878;}\n"
".socket-jack.closed .ds-pin{stroke:#90e6ad;}\n"
".socket-number{font:11px monospace;color:#c0ccd5;}\n"
".socket-board.stale{opacity:.45;}.socket-board.stale .socket-lamp{box-shadow:none!important;}\n"
".monitor-legend{display:flex;gap:10px 18px;flex-wrap:wrap;margin-top:14px;font-size:11px;color:var(--muted);}\n"
".monitor-legend span{display:inline-flex;align-items:center;gap:6px;}.legend-dot{width:11px;height:11px;border:1px solid #52616e;border-radius:50%;display:inline-block;background:#151e27;}.legend-dot.closed{border-color:var(--green);background:#183c2e;}.legend-dot.flash{outline:1px dashed #8294a1;outline-offset:2px;}\n"
"@media(max-width:480px){.tab{font-size:10px;letter-spacing:0;padding:12px 3px;}.socket-board{padding:10px 4px;gap:6px;}.socket-unit{width:calc((100% - 28px)/11);gap:4px;}.socket-row{gap:2px;}.socket-number{font-size:10px;}#monitorPanel{padding:16px 10px;}}\n"
"/* DD-50 and DE-9 panel; scroll only the panel on small screens. */\n"
".container.monitor-wide{max-width:1180px;}\n"
".socket-scroll{overflow-x:auto;border:1px solid #344451;border-radius:4px;background:#0b1219;}\n"
".socket-board{min-width:720px;border:0;padding:16px 14px;gap:12px;}\n"
".socket-row{gap:clamp(4px,1vw,12px);padding:4px 0;}\n"
".socket-row:nth-child(4){border-bottom:1px solid #30404d;padding-bottom:18px;}\n"
".socket-unit{width:11%;max-width:122px;gap:5px;}\n"
".socket-unit.de9{width:5.8%;max-width:64px;}\n"
".socket-lamp{width:34px;height:9px;border-radius:999px;border:1px solid #4b5964;}\n"
".socket-jack{aspect-ratio:126/36;}\n"
".socket-unit.de9 .socket-jack{aspect-ratio:64/35;}\n"
".socket-number{font-size:11px;}\n"
".legend-dot.flash{width:22px;height:7px;border-radius:999px;}\n"
".legend-dot.led-off{width:22px;height:7px;border-radius:999px;}\n"
"@media(max-width:480px){.socket-board{padding:12px 8px;}.socket-row{gap:5px;}.socket-unit{gap:4px;}}\n"
"</style>\n"
"<script>\n"
"function $(id){return document.getElementById(id);}\n"
"var okCounter=0,errCounter=0,ping=0,requestStart=0,pollTimer=null;\n"
"function isAuthenticated(){\n"
"return sessionStorage.getItem('stm32_auth')==='1';\n"
"}\n"
"function setAuthenticated(state){\n"
"if(state)sessionStorage.setItem('stm32_auth','1');\n"
"else sessionStorage.removeItem('stm32_auth');\n"
"}\n"
"function showLogin(){\n"
"$('loginScreen').classList.remove('hidden');\n"
"$('mainContent').classList.remove('visible');\n"
"$('loginUser').value='';\n"
"$('loginPass').value='';\n"
"$('loginError').innerHTML='';\n"
"$('loginUser').focus();\n"
"}\n"
"function showMain(){\n"
"$('loginScreen').classList.add('hidden');\n"
"$('mainContent').classList.add('visible');\n"
"init();\n"
"}\n"
"function doLogin(){\n"
"var user=$('loginUser').value.trim();\n"
"var pass=$('loginPass').value;\n"
"var btn=document.querySelector('.login-btn');\n"
"if(!user || !pass){$('loginError').textContent='Введите логин и пароль';return;}\n"
"$('loginError').textContent='Проверка учетных данных…';\n"
"$('loginError').className='login-error checking';\n"
"btn.disabled=true;\n"
"btn.textContent='ПОДКЛЮЧЕНИЕ…';\n"
"var xhr=new XMLHttpRequest();\n"
"var finished=false;\n"
"function finish(){if(finished)return;finished=true;btn.disabled=false;btn.textContent='ВОЙТИ В СИСТЕМУ';}\n"
"xhr.open('POST','/login.cgi',true);\n"
"xhr.setRequestHeader('Content-Type','application/x-www-form-urlencoded; charset=UTF-8');\n"
"xhr.timeout=8000;\n"
"xhr.onreadystatechange=function(){\n"
"if(xhr.readyState!==4)return;\n"
"finish();\n"
"if(xhr.status===200){\n"
"var response=(xhr.responseText||'').trim();\n"
"var accepted=false;\n"
"try{var obj=JSON.parse(response);accepted=(String(obj.login)==='1');}catch(e){accepted=/^(?:login\\s*)?1$/i.test(response);}\n"
"if(accepted){setAuthenticated(true);$('loginError').textContent='';$('loginError').className='login-error';showMain();}\n"
"else{$('loginError').textContent='Доступ запрещён. Проверьте логин и пароль.';$('loginError').className='login-error';$('loginPass').value='';$('loginPass').focus();}\n"
"}else{$('loginError').textContent='Нет ответа от устройства. Повторите попытку.';$('loginError').className='login-error';}\n"
"};\n"
"xhr.onerror=function(){finish();$('loginError').textContent='Ошибка соединения с устройством.';$('loginError').className='login-error';};\n"
"xhr.ontimeout=function(){finish();$('loginError').textContent='Время ожидания ответа истекло.';$('loginError').className='login-error';};\n"
"xhr.send('login='+encodeURIComponent(user)+'&password='+encodeURIComponent(pass));\n"
"}\n"
"function doLogout(){\n"
"if(pollTimer){clearInterval(pollTimer);pollTimer=null;}\n"
"setAuthenticated(false);\n"
"showLogin();\n"
"}\n"
"function showSpinner(){$('spinner').style.display='block';}\n"
"function hideSpinner(){$('spinner').style.display='none';}\n"
"function setOnline(state){\n"
"var o=$('online');\n"
"if(state)o.classList.add('online');\n"
"else o.classList.remove('online');\n"
"}\n"
"function updateStats(){\n"
"$('okCnt').innerHTML=okCounter;\n"
"$('errCnt').innerHTML=errCounter;\n"
"$('ping').innerHTML=ping+' ms';\n"
"}\n"
"// Один HTTP-сокет W5500: не отправляем параллельные запросы.\n"
"var requestBusy=false,activeTab='network',socketLimit=54,modeLoaded=false;\n"
"function request(method,url,data,callback,onError,quiet){\n"
" if(!isAuthenticated()){showLogin();return false;}\n"
" if(requestBusy){if(onError&&!quiet)onError('Устройство занято. Повторите запрос.');return false;}\n"
" requestBusy=true;\n"
" if(!quiet)showSpinner();\n"
" var started=Date.now(),xhr=new XMLHttpRequest();\n"
" xhr.open(method,url,true);\n"
" xhr.timeout=5000;\n"
" if(method==='POST')xhr.setRequestHeader('Content-Type','application/x-www-form-urlencoded');\n"
" xhr.onreadystatechange=function(){\n"
"  if(xhr.readyState!==4)return;\n"
"  requestBusy=false;hideSpinner();ping=Date.now()-started;\n"
"  if(!isAuthenticated())return;\n"
"  var obj,err='';\n"
"  if(xhr.status===200){try{obj=JSON.parse(xhr.responseText);}catch(e){err='Некорректный JSON от устройства.';}}\n"
"  else err='Нет ответа от устройства (HTTP '+xhr.status+').';\n"
"  if(!err){okCounter++;setOnline(true);updateStats();$('lastTime').textContent=new Date().toLocaleTimeString();if(callback)callback(obj);}\n"
"  else{errCounter++;setOnline(false);updateStats();if(onError)onError(err);else console.log(err);}\n"
" };\n"
" try{xhr.send(data);}catch(e){requestBusy=false;hideSpinner();if(onError)onError('Ошибка отправки запроса.');return false;}\n"
" return true;\n"
"}\n"
"function loadSettings(){\n"
"request('GET','/settings.cgi?'+Date.now(),null,function(obj){\n"
"$('fwVersion').innerHTML=obj.fw||'---';\n"
"$('macAddr').innerHTML=obj.mac||'---';\n"
"$('staticIp').innerHTML=obj.static_ip||'---';\n"
"$('subnetMask').innerHTML=obj.mask||'---';\n"
"$('dynamicIp').innerHTML=obj.dynamic_ip||'---';\n"
"$('newStaticIp').value=obj.static_ip||'';\n"
"$('newSubnetMask').value=obj.mask||'';\n"
"$('dhcpState').checked=!!obj.dhcp;\n"
"$('useDhcp').checked=!!obj.dhcp;\n"
"$('lastTime').innerHTML=new Date().toLocaleTimeString();\n"
"});\n"
"}\n"
"function saveSettings(){\n"
"var ip=$('newStaticIp').value;\n"
"var mask=$('newSubnetMask').value;\n"
"var dhcp=$('useDhcp').checked?2:1;\n"
"request('POST','/settings.cgi','save=1&ip='+ip+'&mask='+mask+'&dhcp='+dhcp,function(){\n"
"console.log('SAVE OK');\n"
"});\n"
"}\n"
"function applySettings(){\n"
"var ip=$('newStaticIp').value;\n"
"var mask=$('newSubnetMask').value;\n"
"var dhcp=$('useDhcp').checked?2:1;\n"
"request('POST','/settings.cgi','apply=1&ip='+ip+'&mask='+mask+'&dhcp='+dhcp,function(){\n"
"console.log('APPLY OK');\n"
"setTimeout(loadSettings,600);\n"
"});\n"
"}\n"
"function rebootSTM32(){\n"
"if(!confirm('Перезагрузить STM32?'))return;\n"
"request('POST','/reboot.cgi','reboot=1',function(){\n"
"console.log('REBOOT SENT');\n"
"});\n"
"}\n"
"var modeNames=['SEQUENCE','SINGLE','MULTI','SELF TEST'];\n"
"var modeHints=['Последовательная проверка разъёмов по заданному порядку.','Последовательная проверка с возвратом к ошибочному подключению.','Одновременная проверка всех указанных разъёмов.','Самотестирование всех разъёмов; отслеживание после завершения не используется.'];\n"
"function modeMessage(msg,kind){$('modeMessage').textContent=msg;$('modeMessage').className=kind||'';}\n"
"function modeChanged(){\n"
" var self=$('ledMode').value==='3';\n"
" $('modeHelp').textContent=modeHints[Number($('ledMode').value)];\n"
" $('ledTracking').disabled=self;\n"
" $('ledSequence').disabled=self;\n"
" $('colorErr').disabled=self;$('lightErr').disabled=self;\n"
" $('seqHelp').textContent=self?'SELF TEST проверяет все '+socketLimit+' разъёмов. Цвет ошибки не используется.':'Номера через запятую, диапазоны через : или -. Порядок сохраняется; повторы запрещены.';\n"
"}\n"
"function selectTab(tab){\n"
" activeTab=tab;\n"
" $('monitorPanel').closest('.container').classList.toggle('monitor-wide',tab==='monitor');\n"
" ['network','led','monitor'].forEach(function(t){var selected=t===tab;$(t+'Panel').hidden=!selected;$(t+'Tab').classList.toggle('active',selected);$(t+'Tab').setAttribute('aria-selected',String(selected));});\n"
" if(tab==='led'){modeChanged();loadMode(!modeLoaded);}\n"
" else if(tab==='monitor'){buildMonitor();monitorLost('WAITING');loadMonitor();}\n"
" else loadSettings();\n"
"}\n"
"function parseSequence(text){\n"
" var out=[],used=new Set();\n"
" if(!text.trim())throw Error('Введите последовательность разъёмов.');\n"
" text.split(',').forEach(function(token){\n"
"  var m=token.trim().match(/^(\\d+)(?:\\s*[:-]\\s*(\\d+))?$/);\n"
"  if(!m)throw Error('Неверный элемент: '+token);\n"
"  var first=Number(m[1]),last=m[2]?Number(m[2]):first;\n"
"  if(first<1||last>socketLimit||first>last)throw Error('Допустимые номера: 1–'+socketLimit+'; диапазоны по возрастанию.');\n"
"  for(var i=first;i<=last;i++){if(used.has(i))throw Error('Повтор разъёма: '+i);used.add(i);out.push(i);}\n"
" });\n"
" return out;\n"
"}\n"
"function displayModeState(obj){\n"
" $('actualMode').textContent=modeNames[obj.mode]||'---';\n"
" $('modeReady').textContent=obj.ready===0?'STOP':obj.ready===1?'WORKING':obj.ready===2?(obj.tracking&&obj.mode!==3?'READY / TRACK':'READY'):'---';\n"
" var text=obj.completed+'/'+obj.count;\n"
" if(obj.ready===1&&obj.current)text+=' | № '+obj.current;\n"
" $('modeProgress').textContent=text;\n"
"}\n"
"function fillMode(obj){\n"
" socketLimit=obj.limit||54;$('socketLimit').textContent=socketLimit;\n"
" $('ledMode').value=String(obj.mode);\n"
" $('ledTracking').checked=!!obj.tracking;\n"
" $('colorOn').value=obj.colors[0];$('colorOff').value=obj.colors[1];$('colorErr').value=obj.colors[2];\n"
" ['lightOn','lightOff','lightErr'].forEach(function(id,i){$(id).value=obj.status[i]===2?'2':'1';});\n"
" $('ledSequence').value=obj.seq.join(',');\n"
" modeChanged();modeLoaded=true;\n"
"}\n"
"function loadMode(full){\n"
" request('GET','/mode.cgi?'+Date.now(),null,function(obj){\n"
"  if(!obj||obj.ok!==1){if(full)modeMessage('Не удалось прочитать параметры.','error');return;}\n"
"  displayModeState(obj);\n"
"  if(full){fillMode(obj);modeMessage(obj.status.some(function(v){return v!==1&&v!==2;})?'Параметры прочитаны. Не заданная индикация отображается как горение.':'Параметры прочитаны.','success');}\n"
" },function(msg){if(full)modeMessage(msg,'error');else $('modeReady').textContent='NO LINK';},!full);\n"
"}\n"
"function sendMode(action){\n"
" var body='action='+action;\n"
" if(action!=='stop'){\n"
"  var self=$('ledMode').value==='3',seq;\n"
"  try{seq=self?[]:parseSequence($('ledSequence').value);}catch(e){modeMessage(e.message,'error');return;}\n"
"  body+='&mode='+$('ledMode').value+'&track='+(!self&&$('ledTracking').checked?1:0);\n"
"  body+='&c0='+$('colorOn').value.slice(1)+'&c1='+$('colorOff').value.slice(1)+'&c2='+$('colorErr').value.slice(1);\n"
"  body+='&s0='+$('lightOn').value+'&s1='+$('lightOff').value+'&s2='+$('lightErr').value;\n"
"  body+='&seq='+encodeURIComponent(seq.join(','));\n"
" }\n"
" request('POST','/mode.cgi',body,function(obj){\n"
"  if(!obj||obj.ok!==1){var errors={action:'Неизвестная команда.',parameters:'Недопустимые параметры режима, цвета или индикации.',sequence:'Некорректная последовательность.'};modeMessage(errors[obj&&obj.error]||'Устройство отклонило команду.','error');return;}\n"
"  displayModeState(obj);\n"
"  if(action!=='stop')fillMode(obj);\n"
"  modeMessage(action==='start'?'Режим запущен.':action==='stop'?'Режим остановлен.':'Параметры применены.','success');\n"
" },function(msg){modeMessage(msg,'error');});\n"
"}\n"
"\n"
"// Monitor uses one read-only request for the entire panel.\n"
"var monitorUnits=[], monitorInterval=400;\n"
"var de9Icon=\"<svg viewBox='0 0 64 35' aria-hidden='true'><rect class='ds-flange' x='1' y='7' width='62' height='21' rx='4'/><circle class='ds-screw' cx='6.5' cy='17.5' r='3'/><circle class='ds-screw' cx='57.5' cy='17.5' r='3'/><path class='ds-shell' d='M15 4 H49 Q54 4 52 10 L48 27 Q47 31 43 31 H21 Q17 31 16 27 L12 10 Q10 4 15 4Z'/><path class='ds-insert' d='M17 8 H47 Q49 8 48 11 L44 25 Q44 27 41 27 H23 Q20 27 20 25 L16 11 Q15 8 17 8Z'/><circle class='ds-pin' cx='20' cy='14' r='1.8'/><circle class='ds-pin' cx='26' cy='14' r='1.8'/><circle class='ds-pin' cx='32' cy='14' r='1.8'/><circle class='ds-pin' cx='38' cy='14' r='1.8'/><circle class='ds-pin' cx='44' cy='14' r='1.8'/><circle class='ds-pin' cx='23' cy='21' r='1.8'/><circle class='ds-pin' cx='29' cy='21' r='1.8'/><circle class='ds-pin' cx='35' cy='21' r='1.8'/><circle class='ds-pin' cx='41' cy='21' r='1.8'/></svg>\";\n"
"// DD-50: 17 + 16 + 17 contacts, generated once and reused.\n"
"function makeDD50(){\n"
" var svg=\"<svg viewBox='0 0 126 36' aria-hidden='true'><rect class='ds-flange' x='1' y='6' width='124' height='24' rx='4'/><circle class='ds-screw' cx='7' cy='18' r='3.2'/><circle class='ds-screw' cx='119' cy='18' r='3.2'/><path class='ds-shell' d='M17 2 H109 Q114 2 113 8 L108 29 Q107 34 102 34 H24 Q19 34 18 29 L13 8 Q12 2 17 2Z'/><path class='ds-insert' d='M19 6 H107 L103 30 H23 Z'/>\";\n"
" [17,16,17].forEach(function(n,r){\n"
"  for(var i=0;i<n;i++){\n"
"   var x=63+(i-(n-1)/2)*4.6;\n"
"   svg+=\"<circle class='ds-pin' cx='\"+x.toFixed(1)+\"' cy='\"+(11+r*7)+\"' r='1.45'/>\";\n"
"  }\n"
" });\n"
" return svg+'</svg>';\n"
"}\n"
"var dd50Icon=makeDD50();\n"
"function buildMonitor(){\n"
" if(monitorUnits.length)return;\n"
" var board=$('socketBoard'),number=0;\n"
" [8,8,8,8,11,11].forEach(function(count,rowIndex){\n"
"  var dd50=rowIndex<4, type=dd50?'DD-50':'DE-9';\n"
"  var row=document.createElement('div');row.className='socket-row';\n"
"  for(var i=0;i<count;i++){\n"
"   number++;\n"
"   var unit=document.createElement('div'),lamp=document.createElement('div'),jack=document.createElement('div'),label=document.createElement('div');\n"
"   unit.className='socket-unit '+(dd50?'dd50':'de9');lamp.className='socket-lamp';jack.className='socket-jack';label.className='socket-number';label.textContent=String(number);\n"
"   jack.innerHTML=dd50?dd50Icon:de9Icon;\n"
"   unit.title=type+' / '+number+' | Нет данных';unit.appendChild(lamp);unit.appendChild(jack);unit.appendChild(label);row.appendChild(unit);\n"
"   monitorUnits.push({unit:unit,lamp:lamp,jack:jack,type:type});\n"
"  }\n"
"  board.appendChild(row);\n"
" });\n"
"}\n"
"function monitorLost(message){\n"
" $('monitorLink').textContent=message;$('monitorLink').className='lost';$('socketBoard').classList.add('stale');\n"
"}\n"
"function displayMonitor(obj){\n"
" if(obj&&obj.ok===1&&obj.count!==54){monitorLost('EXPECTED 54 / GOT '+obj.count);return;}\n"
" if(!obj||obj.ok!==1||obj.count!==54||!Array.isArray(obj.leds)||obj.leds.length!==54||!obj.leds.every(function(v){return Array.isArray(v)&&v.length===3&&typeof v[0]==='string'&&/^#[0-9a-f]{6}$/i.test(v[0])&&Number.isInteger(v[1])&&v[1]>=0&&v[1]<=4&&(v[2]===0||v[2]===1);})){monitorLost('INVALID DATA');return;}\n"
" var connected=0,lit=0;\n"
" obj.leds.forEach(function(v,i){\n"
"  var el=monitorUnits[i],color=v[0],on=color.toUpperCase()!=='#000000',flashing=v[1]>=2,closed=v[2]===1;\n"
"  if(closed)connected++;if(on)lit++;\n"
"  el.lamp.style.backgroundColor=on?color:'#151e27';el.lamp.style.boxShadow=on?'0 0 9px '+color:'none';\n"
"  el.lamp.classList.toggle('flash-mark',flashing);el.jack.classList.toggle('closed',closed);\n"
"  var text=el.type+' / '+(i+1)+' | '+(closed?'Замкнут':'Разомкнут')+' | RGB '+color+' | '+(flashing?'Мигание':on?'Горение':'Выключен');\n"
"  el.unit.title=text;el.unit.setAttribute('aria-label',text);\n"
" });\n"
" $('monitorMode').textContent=modeNames[obj.mode]||'---';\n"
" $('monitorReady').textContent=obj.ready===0?'STOP':obj.ready===1?'WORKING':obj.ready===2?(obj.tracking&&obj.mode!==3?'READY / TRACK':'READY'):'---';\n"
" $('monitorConnected').textContent=connected+'/54';$('monitorLit').textContent=lit+'/54';\n"
" $('monitorTime').textContent=new Date().toLocaleTimeString();$('monitorLink').textContent='LIVE';$('monitorLink').className='live';$('socketBoard').classList.remove('stale');\n"
"}\n"
"function loadMonitor(){\n"
" if(activeTab!=='monitor'||requestBusy)return;\n"
" buildMonitor();\n"
" request('GET','/monitor.cgi?'+Date.now(),null,function(obj){if(activeTab==='monitor')displayMonitor(obj);},function(){if(activeTab==='monitor')monitorLost('NO LINK');},true);\n"
"}\n"
"\n"
"function init(){\n"
" modeLoaded=false;selectTab('network');\n"
" if(pollTimer)clearInterval(pollTimer);\n"
" var lastMode=Date.now(),lastNetwork=Date.now();\n"
" pollTimer=setInterval(function(){\n"
"  if(!isAuthenticated()||requestBusy)return;\n"
"  var now=Date.now();\n"
"  if(activeTab==='monitor'){loadMonitor();}\n"
"  else if(activeTab==='led'&&now-lastMode>=2000){lastMode=now;loadMode(!modeLoaded);}\n"
"  else if(activeTab==='network'&&now-lastNetwork>=8000){lastNetwork=now;loadSettings();}\n"
" },monitorInterval);\n"
"}\n"
"window.onload=function(){\n"
"if(isAuthenticated()){\n"
"showMain();\n"
"}else{\n"
"showLogin();\n"
"}\n"
"// Enter на форме логина\n"
"$('loginPass').addEventListener('keydown',function(e){\n"
"if(e.key==='Enter')doLogin();\n"
"});\n"
"$('loginUser').addEventListener('keydown',function(e){\n"
"if(e.key==='Enter')$('loginPass').focus();\n"
"});\n"
"};\n"
"</script>\n"
"</head>\n"
"<body>\n"
"<div id='spinner'></div>\n"
"<!-- LOGIN SCREEN -->\n"
"<div id='loginScreen'>\n"
"<div class='login-card'>\n"
"<div class=\"brand-mark\">CL<span>•</span></div>\n"
"<h1>CONTROL LED</h1>\n"
"<div class='subtitle'>Войдите для управления</div>\n"
"<label>Логин</label>\n"
"<input type='text' id='loginUser' placeholder='Введите логин' autocomplete='username'>\n"
"<label>Пароль</label>\n"
"<input type='password' id='loginPass' placeholder='Введите пароль' autocomplete='current-password'>\n"
"<button class='login-btn' onclick='doLogin()'>ВОЙТИ В СИСТЕМУ</button>\n"
"<div class='login-error' id='loginError'></div>\n"
"</div>\n"
"</div>\n"
"<!-- MAIN CONTENT -->\n"
"<div id='mainContent'>\n"
"<div class='header'>\n"
"<div class='title'>Control LED</div>\n"
"<div class='statusArea'>\n"
"<div id='online'></div>\n"
"<span>ONLINE</span>\n"
"<button class='logout-btn' onclick='doLogout()'>Выйти</button>\n"
"</div>\n"
"</div>\n"
"<div class='container'>\n"
"<div class='tabs' role='tablist' aria-label='Управление устройством'>\n"
"<button type='button' id='networkTab' role='tab' aria-controls='networkPanel' aria-selected='true' class='tab active' onclick=\"selectTab('network')\">NETWORK SETTINGS</button>\n"
"<button type='button' id='ledTab' role='tab' aria-controls='ledPanel' aria-selected='false' class='tab' onclick=\"selectTab('led')\">LED CONTROL</button>\n"
"<button type='button' id='monitorTab' role='tab' aria-controls='monitorPanel' aria-selected='false' class='tab' onclick=\"selectTab('monitor')\">MONITOR</button>\n"
"</div>\n"
"<div class='card' id='networkPanel' role='tabpanel' aria-labelledby='networkTab'>\n"
"<h2>Network Settings</h2>\n"
"<div class='row'><span>Firmware</span><span id='fwVersion' class='value'>---</span></div>\n"
"<div class='row'><span>MAC Address</span><span id='macAddr' class='value'>---</span></div>\n"
"<div class='row'><span>Static IP</span><span id='staticIp' class='value'>---</span></div>\n"
"<div class='row'><span>Subnet Mask</span><span id='subnetMask' class='value'>---</span></div>\n"
"<div class='row'><span>Dynamic IP</span><span id='dynamicIp' class='value'>---</span></div>\n"
"<div class='row'>\n"
"<span>DHCP Status</span>\n"
"<label class='switch'><input type='checkbox' id='dhcpState' disabled><span class='slider'></span></label>\n"
"</div>\n"
"<div style='height:16px'></div>\n"
"<div class='row'>\n"
"<span>New Static IP</span>\n"
"<input id='newStaticIp' type='text' placeholder='192.168.1.100'>\n"
"</div>\n"
"<div class='row'>\n"
"<span>New Subnet Mask</span>\n"
"<input id='newSubnetMask' type='text' placeholder='255.255.255.0'>\n"
"</div>\n"
"<div class='row'>\n"
"<span>Use DHCP</span>\n"
"<label class='switch'><input type='checkbox' id='useDhcp'><span class='slider'></span></label>\n"
"</div>\n"
"<div class='buttons'>\n"
"<button class='btn green' onclick='saveSettings()'>SAVE</button>\n"
"<button class='btn yellow' onclick='applySettings()'>APPLY</button>\n"
"<button class='btn red' onclick='rebootSTM32()'>REBOOT</button>\n"
"</div>\n"
"</div>\n"
"<div class='card' id='ledPanel' role='tabpanel' aria-labelledby='ledTab' hidden>\n"
"<div class='mode-top'><h2>LED Control</h2><button class='small-btn' type='button' onclick='loadMode(true)'>READ / ЧИТАТЬ</button></div>\n"
"<div class='mode-state'><div>Режим: <strong id='actualMode'>---</strong></div><div>Состояние: <strong id='modeReady'>---</strong></div><div>Прогресс: <strong id='modeProgress'>---</strong></div></div>\n"
"<div class='row'><label for='ledMode'>Режим работы</label><select id='ledMode' onchange='modeChanged()'><option value='0'>SEQUENCE</option><option value='1'>SINGLE</option><option value='2'>MULTI</option><option value='3'>SELF TEST</option></select></div>\n"
"<p class='mode-help' id='modeHelp'></p>\n"
"<div class='row'><span>Отслеживание подключений после завершения</span><label class='switch'><input type='checkbox' id='ledTracking' aria-label='Отслеживание подключений'><span class='slider'></span></label></div>\n"
"<table class='indication-table'><thead><tr><th>Состояние разъёма</th><th>Цвет</th><th>Индикация</th></tr></thead><tbody>\n"
"<tr><td>Ожидание подключения</td><td><input type='color' id='colorOn' value='#00ff00' aria-label='Цвет ожидания'></td><td><select id='lightOn' aria-label='Индикация ожидания'><option value='1'>Горение</option><option value='2'>Мигание</option></select></td></tr>\n"
"<tr><td>Подключение выполнено</td><td><input type='color' id='colorOff' value='#0000ff' aria-label='Цвет подключения'></td><td><select id='lightOff' aria-label='Индикация подключения'><option value='1'>Горение</option><option value='2'>Мигание</option></select></td></tr>\n"
"<tr><td>Ошибка подключения</td><td><input type='color' id='colorErr' value='#ff0000' aria-label='Цвет ошибки'></td><td><select id='lightErr' aria-label='Индикация ошибки'><option value='1'>Горение</option><option value='2'>Мигание</option></select></td></tr>\n"
"</tbody></table>\n"
"<label for='ledSequence' class='seq-field'>Текущая последовательность (разъёмы 1–<span id='socketLimit'>54</span>)</label>\n"
"<textarea id='ledSequence' maxlength='256' spellcheck='false' placeholder='1,5,8,10:15,20'></textarea>\n"
"<p class='mode-help' id='seqHelp'>Номера через запятую, диапазоны через : или -. Порядок сохраняется; повторы запрещены.</p>\n"
"<div class='buttons'>\n"
"<button type='button' class='btn yellow' onclick=\"sendMode('apply')\">APPLY</button>\n"
"<button type='button' class='btn green' onclick=\"sendMode('start')\">START</button>\n"
"<button type='button' class='btn red' onclick=\"sendMode('stop')\">STOP</button>\n"
"</div>\n"
"<p class='mode-help'>APPLY — установить параметры и остановить текущий цикл. START — применить и запустить с начала. STOP — остановить и погасить индикацию.</p>\n"
"<div id='modeMessage' role='status' aria-live='polite'></div>\n"
"</div>\n"
"<div class='card' id='monitorPanel' role='tabpanel' aria-labelledby='monitorTab' hidden>\n"
"<div class='monitor-top'><h2>Socket Monitor / 54</h2><span id='monitorLink'>WAITING</span></div>\n"
"<div class='monitor-summary'><div>Режим: <strong id='monitorMode'>---</strong></div><div>Состояние: <strong id='monitorReady'>---</strong></div><div>Замкнуто: <strong id='monitorConnected'>---/54</strong></div><div>Светится: <strong id='monitorLit'>---/54</strong></div></div>\n"
"<div class='socket-scroll'><div id='socketBoard' class='socket-board stale' aria-label='Панель из 54 разъёмов: 32 DD-50 и 22 DE-9'></div></div>\n"
"<div class='monitor-legend'><span><i class='legend-dot closed'></i>Разъём замкнут</span><span><i class='legend-dot led-off'></i>LED выключен</span><span><i class='legend-dot flash'></i>Режим мигания</span></div>\n"
"<p class='mode-help'>Светодиоды над разъёмами отображают RGB из буфера WS2812. Пунктир вокруг LED — задан режим мигания. При потере связи панель затемняется.</p>\n"
"<p class='mode-help'>Опрос: 400 мс · Последний ответ: <strong id='monitorTime'>---</strong></p>\n"
"</div>\n"
"</div>\n"
"<div class='footer'>\n"
"<div>OK: <span id='okCnt'>0</span></div>\n"
"<div>ERR: <span id='errCnt'>0</span></div>\n"
"<div>PING: <span id='ping'>0 ms</span></div>\n"
"<div>LAST: <span id='lastTime'>---</span></div>\n"
"</div>\n"
"</div>\n"
"</body>\n"
"</html>\n";

/* ===== LED mode CGI =====
 * GET  /mode.cgi: actual settings and execution state.
 * POST /mode.cgi: action=apply|start|stop.
 * Uses the same State_mode and State_led objects as the SCPI server.
 */
static int mode_hex_digit(unsigned char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

/* Extract and URL-decode a single form parameter into a bounded buffer. */
static int mode_form_field(const char *uri, const char *key,
                           char *dst, size_t capacity)
{
    size_t n = strlen(key), pos = 0;
    const char *p = uri;
    if (!uri || !capacity) return 0;
    while ((p = strstr(p, key)) != NULL) {
        if ((p == uri || p[-1] == '&' || p[-1] == '?' ||
             isspace((unsigned char)p[-1])) && p[n] == '=') {
            p += n + 1;
            while (*p && *p != '&' && *p != '\r' && *p != '\n') {
                unsigned char c = (unsigned char)*p++;
                if (c == '%') {
                    if (!p[0] || !p[1]) return 0;
                    int hi = mode_hex_digit((unsigned char)p[0]);
                    int lo = mode_hex_digit((unsigned char)p[1]);
                    if (hi < 0 || lo < 0) return 0;
                    c = (unsigned char)((hi << 4) | lo);
                    p += 2;
                } else if (c == '+') c = ' ';
                if (c < 32 || c >= 127 || pos + 1 >= capacity) return 0;
                dst[pos++] = (char)c;
            }
            dst[pos] = '\0';
            return 1;
        }
        p += n;
    }
    return 0;
}

static int mode_read_number(const char *uri, const char *key,
                            unsigned min, unsigned max, uint8_t *value)
{
    char s[4];
    if (!mode_form_field(uri, key, s, sizeof(s)) || !s[0] || s[1] ||
        s[0] < '0' || s[0] > '9') return 0;
    unsigned n = (unsigned)(s[0] - '0');
    if (n < min || n > max) return 0;
    *value = (uint8_t)n;
    return 1;
}

static int mode_read_color(const char *uri, const char *key, uint32_t *value)
{
    char s[8];
    uint32_t rgb = 0;
    if (!mode_form_field(uri, key, s, sizeof(s)) || strlen(s) != 6) return 0;
    for (unsigned i = 0; i < 6; ++i) {
        int d = mode_hex_digit((unsigned char)s[i]);
        if (d < 0) return 0;
        rgb = (rgb << 4) | (uint32_t)d;
    }
    *value = rgb;
    return 1;
}

static const char *mode_skip_spaces(const char *p)
{
    while (*p == ' ') ++p;
    return p;
}

static int mode_socket_number(const char **cursor, unsigned *out)
{
    const char *p = mode_skip_spaces(*cursor);
    unsigned n = 0;
    if (*p < '0' || *p > '9') return 0;
    do {
        n = n * 10U + (unsigned)(*p++ - '0');
        if (n > SOCKET_COUNT) return 0;
    } while (*p >= '0' && *p <= '9');
    if (!n) return 0;
    *out = n;
    *cursor = mode_skip_spaces(p);
    return 1;
}

/* Parse 1-based socket numbers/ranges, store 0-based indexes in SEQ.
 * Reject duplicates, invalid syntax, reversed ranges and overflow.
 */
static int mode_parse_sequence(const char *p, _State_mode *cfg)
{
    uint8_t used[SOCKET_COUNT] = {0};
    cfg->count_SEQ = 0;
    memset(cfg->SEQ, 0, sizeof(cfg->SEQ));
    for (;;) {
        unsigned first, last;
        if (!mode_socket_number(&p, &first)) return 0;
        last = first;
        if (*p == ':' || *p == '-') {
            ++p;
            if (!mode_socket_number(&p, &last) || last < first) return 0;
        }
        for (unsigned n = first; n <= last; ++n) {
            if (used[n - 1] || cfg->count_SEQ >= SOCKET_COUNT) return 0;
            used[n - 1] = 1;
            cfg->SEQ[cfg->count_SEQ++] = (uint8_t)(n - 1);
        }
        if (!*p) return 1;
        if (*p++ != ',') return 0;
    }
}

static uint8_t mode_error_cgi(uint8_t *buf, uint16_t *len, const char *error)
{
    int n = snprintf((char *)buf, HTTP_SIZE_TX_BUF,
                     "{\"ok\":0,\"error\":\"%s\"}", error);
    if (n < 0 || n >= HTTP_SIZE_TX_BUF) { *len = 0; return 0; }
    *len = (uint16_t)n;
    return 1;
}

static int mode_append(uint8_t *buf, size_t *used, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf((char *)buf + *used, HTTP_SIZE_TX_BUF - *used, fmt, ap);
    va_end(ap);
    if (n < 0 || (size_t)n >= HTTP_SIZE_TX_BUF - *used) return 0;
    *used += (size_t)n;
    return 1;
}

static uint8_t mode_get_cgi(uint8_t *buf, uint16_t *len)
{
    const _State_mode *m = &State_mode;
    unsigned count = m->count_SEQ;
    unsigned completed = 0, current = 0;
    size_t used = 0;
    if (count > SOCKET_COUNT) return mode_error_cgi(buf, len, "sequence");
    /* SELF TEST always uses all sockets, not the previously selected group. */
    if (m->mode[0] == SELF_MOD) count = SOCKET_COUNT;
    for (unsigned i = 0; i < count; ++i) {
        unsigned index = m->mode[0] == SELF_MOD ? i : m->SEQ[i];
        if (index >= SOCKET_COUNT) return mode_error_cgi(buf, len, "sequence");
        if (State_led[index].state_check == SOCKET_COMPLETE &&
            (m->mode[0] == SELF_MOD || State_led[index].state_close == SOCKET_CLOSE))
            ++completed;
    }
    if (m->ready == STATE_READY_WORK &&
        (m->mode[0] == SEQUENCE_MOD || m->mode[0] == SINGLE_MOD) &&
        m->current_led < count)
        current = (unsigned)m->SEQ[m->current_led] + 1U;
    if (!mode_append(buf, &used,
        "{\"ok\":1,\"mode\":%u,\"tracking\":%u,\"ready\":%u,"
        "\"limit\":%u,\"count\":%u,\"completed\":%u,\"current\":%u,"
        "\"colors\":[\"#%06lX\",\"#%06lX\",\"#%06lX\"],"
        "\"status\":[%u,%u,%u],\"seq\":[",
        (unsigned)m->mode[0], (unsigned)m->mode[1], (unsigned)m->ready,
        (unsigned)SOCKET_COUNT, count, completed, current,
        (unsigned long)(m->collor_led_on & 0xFFFFFFUL),
        (unsigned long)(m->collor_led_off & 0xFFFFFFUL),
        (unsigned long)(m->collor_err & 0xFFFFFFUL),
        (unsigned)m->status[0], (unsigned)m->status[1], (unsigned)m->status[2]))
        return mode_error_cgi(buf, len, "response");
    for (unsigned i = 0; i < count; ++i) {
        unsigned index = m->mode[0] == SELF_MOD ? i : m->SEQ[i];
        if (!mode_append(buf, &used, "%s%u", i ? "," : "", index + 1U))
            return mode_error_cgi(buf, len, "response");
    }
    if (!mode_append(buf, &used, "]}")) return mode_error_cgi(buf, len, "response");
    *len = (uint16_t)used;
    return 1;
}

/* Reset only execution state; preserve configured mode, colors and sequence. */
static void mode_reset_runtime(_State_mode *cfg)
{
    cfg->ready = STATE_READY_STOPE;
    cfg->current_led = 0;
    cfg->flag_err = 0;
    cfg->flag_tst = 0;
    memset(State_led, 0, sizeof(State_led));
    ws2812_init();
    ws2812_update();
}

static uint8_t mode_set_cgi(uint8_t *uri, uint8_t *buf, uint16_t *len)
{
    char action[8], seq[257];
    const char *form = (const char *)uri;
    if (!mode_form_field(form, "action", action, sizeof(action)))
        return mode_error_cgi(buf, len, "action");
    if (strcmp(action, "stop") == 0) {
        mode_reset_runtime(&State_mode);
        return mode_get_cgi(buf, len);
    }
    int start = strcmp(action, "start") == 0;
    if (!start && strcmp(action, "apply") != 0)
        return mode_error_cgi(buf, len, "action");

    /* Validate everything in a local copy before changing the running mode. */
    _State_mode cfg = State_mode;
    if (!mode_read_number(form, "mode", SEQUENCE_MOD, SELF_MOD, &cfg.mode[0]) ||
        !mode_read_number(form, "track", FINISH_MODE, WORKING_MODE, &cfg.mode[1]) ||
        !mode_read_color(form, "c0", &cfg.collor_led_on) ||
        !mode_read_color(form, "c1", &cfg.collor_led_off) ||
        !mode_read_color(form, "c2", &cfg.collor_err) ||
        !mode_read_number(form, "s0", STATUS_LED_ON, STATUS_LED_FLASH, &cfg.status[0]) ||
        !mode_read_number(form, "s1", STATUS_LED_ON, STATUS_LED_FLASH, &cfg.status[1]) ||
        !mode_read_number(form, "s2", STATUS_LED_ON, STATUS_LED_FLASH, &cfg.status[2]))
        return mode_error_cgi(buf, len, "parameters");
    if (cfg.mode[0] == SELF_MOD) {
        cfg.mode[1] = FINISH_MODE;
        cfg.count_SEQ = SOCKET_COUNT;
        for (unsigned i = 0; i < SOCKET_COUNT; ++i) cfg.SEQ[i] = (uint8_t)i;
    } else if (!mode_form_field(form, "seq", seq, sizeof(seq)) ||
               !mode_parse_sequence(seq, &cfg)) {
        return mode_error_cgi(buf, len, "sequence");
    }
    mode_reset_runtime(&cfg);
    if (start) {
        cfg.ready = STATE_READY_WORK;
        if (cfg.mode[0] == SELF_MOD) cfg.flag_tst = STATE_READY_WORK;
    }
    State_mode = cfg;
    return mode_get_cgi(buf, len);
}

/* ===== Read-only socket monitor CGI =====
 * RGB is decoded from the prepared PWM buffer, not the possibly stale
 * State_led.R/G/B fields. Mapping mirrors ws2812_pixel_rgb_to_buf_dma().
 * This is a sample of the prepared frame, not a readback from the LEDs.
 */
static uint8_t monitor_read_pwm_byte(size_t offset)
{
    uint8_t value = 0;
    for (unsigned bit = 0; bit < 8; ++bit)
        value = (uint8_t)((value << 1) | (BUF_DMA[offset + bit] == HIGH));
    return value;
}

static uint32_t monitor_read_rgb(unsigned index)
{
    /* Preserve the current driver's exact physical LED mapping. */
    if (index <= 7U) index = 7U - index;
    else if (index >= 16U && index < 23U) index = 23U - (index - 16U);
    else if (index >= 32U && index <= 41U) index = 41U - (index - 32U);
    size_t base = DELAY_LEN + (size_t)index * LEDS_GRUP * 24U;
    if (base + 23U >= ARRAY_LEN) return 0;
    return ((uint32_t)monitor_read_pwm_byte(base + 8U) << 16) |
           ((uint32_t)monitor_read_pwm_byte(base) << 8) |
           (uint32_t)monitor_read_pwm_byte(base + 16U);
}

static uint8_t monitor_get_cgi(uint8_t *buf, uint16_t *len)
{
    /* Scan into a separate array: monitoring never changes State_led or State_mode. */
    _State_led snapshot[SOCKET_COUNT] = {0};
    CheckState_MUX(snapshot);
    size_t used = 0;
    unsigned active = State_mode.ready == STATE_READY_WORK ||
        (State_mode.ready == STATE_READY && State_mode.mode[1] == WORKING_MODE &&
         State_mode.mode[0] != SELF_MOD);
    if (!mode_append(buf, &used,
        "{\"ok\":1,\"count\":%u,\"mode\":%u,\"tracking\":%u,\"ready\":%u,\"leds\":[",
        (unsigned)SOCKET_COUNT, (unsigned)State_mode.mode[0],
        (unsigned)State_mode.mode[1], (unsigned)State_mode.ready))
        return mode_error_cgi(buf, len, "response");
    for (unsigned i = 0; i < SOCKET_COUNT; ++i) {
        uint32_t rgb = monitor_read_rgb(i);
        unsigned status = State_led[i].status;
        if (status < STATUS_LED_FLASH || status > STATUS_LED_FLASH_ERR || !active)
            status = rgb ? STATUS_LED_ON : STATUS_LED_OFF;
        if (!mode_append(buf, &used, "%s[\"#%06lX\",%u,%u]", i ? "," : "",
            (unsigned long)rgb, status,
            (unsigned)(snapshot[i].state_close == SOCKET_CLOSE)))
            return mode_error_cgi(buf, len, "response");
    }
    if (!mode_append(buf, &used, "]}")) return mode_error_cgi(buf, len, "response");
    *len = (uint16_t)used;
    return 1;
}

// HTTP Server Setup
void httpServer_setup(void)
{
    httpServer_init(http_tx_buf, http_rx_buf, HTTP_MAX_SOCK, sockList);

    reg_httpServer_cbfunc(NVIC_SystemReset, NULL);

    reg_httpServer_webContent((uint8_t*)"index.html", (uint8_t*)http_page );
}

void httpServerRun (void)
{
    for (int sn = 0; sn < HTTP_MAX_SOCK; sn++){
    	httpServer_run(sn);
    }
}

int count  = 0;

uint8_t predefined_get_cgi_processor(uint8_t * uri_name, uint8_t * buf, uint16_t * len)
{
	if (strstr((char*)uri_name, "monitor.cgi"))
        return monitor_get_cgi(buf, len);
    if (strstr((char*)uri_name, "mode.cgi"))
        return mode_get_cgi(buf, len);
    if (strstr((char*)uri_name, "settings.cgi"))
	{
		parser_setting_cgi(buf, len, &netInfo,&NetSettings);
	    return 1;
	}
    return 0;
}

uint8_t predefined_set_cgi_processor(uint8_t * uri_name, uint8_t * uri, uint8_t * buf, uint16_t * len)
{
	if (strcmp((char*)uri_name, "mode.cgi") == 0) {
        return mode_set_cgi(uri, buf, len);
    } else if (strcmp((char*)uri_name, "reboot.cgi") == 0) {
		NVIC_SystemReset();
	} else if (strcmp((char*)uri_name, "settings.cgi") == 0) {
		if (parser_net_settings(uri, buf, len,&NetSettings,&netInfo) != HAL_ERROR);
			return 1;
		return 0;
	} else if (strstr((char*)uri_name, "login.cgi"))
	{
		char login[32] = {0};
		char password[32] = {0};

		char*p_login = strstr((char*)uri, "login=");
		char*p_password = strstr((char*)uri, "password=");
		if (p_login && p_password) {
			p_login+=6;
			p_password+=9;
			if (sscanf(p_login,"%31[^&]",login)!=1) {
				uint8_t *ptr_buf = buf;
				ptr_buf += sprintf((char*) ptr_buf, "{\"login\":0}");
				*len = strlen((char*) buf);
			    return 1;
			} else if (sscanf(p_password,"%31[^\0]",password)!=1) {
				uint8_t *ptr_buf = buf;
				ptr_buf += sprintf((char*) ptr_buf, "{\"login\":0}");
				*len = strlen((char*) buf);
			    return 1;
			}
			if (strcmp(login,LOGIN_USER)==0 && strcmp(password,LOGIN_PASS) == 0) {
				uint8_t *ptr_buf = buf;
				ptr_buf += sprintf((char*) ptr_buf, "{\"login\":1}");
				*len = strlen((char*) buf);
			    return 1;
			}
		}
	}
    return 0;
}
