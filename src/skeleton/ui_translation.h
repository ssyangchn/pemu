#ifndef PEMU_UI_TRANSLATION_H
#define PEMU_UI_TRANSLATION_H

#include <string>
#include <unordered_map>

inline std::string translateUiText(const std::string &text) {
    static const std::unordered_map<std::string, std::string> translations = {
        {"UI_FILTERING", "游戏筛选"}, {"UI_OPTIONS", "界面设置"},
        {"EMULATION", "模拟设置"}, {"GAMEPAD", "手柄按键"},
        {"KEYBOARD", "键盘按键"}, {"OTHER", "其他"},
        {"STATES", "存档"}, {"QUIT", "退出"}, {"GO", "打开"},
        {"MAIN OPTIONS", "主菜单设置"}, {"NAVIGATION", "移动"},
        {"RUN", "开始游戏"}, {"ADD / REMOVE FAVORITE", "添加/移除收藏"},
        {"FAVORITE", "收藏"}, {"SWITCH SYSTEM", "切换系统"},
        {"MAIN MENU", "主菜单"}, {"ROM MENU", "游戏菜单"},
        {"FILTER_FAVORITES", "只看收藏"}, {"FILTER_MISSING", "隐藏缺失游戏"},
        {"FILTER_CLONES", "显示克隆游戏"}, {"FILTER_SYSTEM", "系统"},
        {"FILTER_GENRE", "游戏类型筛选"}, {"FILTER_DATE", "发行日期筛选"},
        {"FILTER_EDITOR", "发行商筛选"}, {"FILTER_DEVELOPER", "开发商筛选"},
        {"FILTER_PLAYERS", "玩家人数筛选"}, {"FILTER_RATING", "评分筛选"},
        {"SHOW_ZIP_NAMES", "显示压缩包文件名"}, {"FULLSCREEN", "全屏"},
        {"SKIN_ASPECT", "界面比例"}, {"FONT_SCALING", "字体大小"},
        {"VIDEO_SNAP_DELAY", "预览延迟"}, {"SKIN", "界面皮肤"},
        {"SCALING", "画面缩放"}, {"SCALING_MODE", "缩放模式"},
        {"FILTER", "画面滤镜"}, {"SHOW_FPS", "显示帧率"},
        {"JOY_DEADZONE", "摇杆死区"}, {"WAIT_RENDERING", "等待渲染"},
        {"JOY_UP", "上方向"}, {"JOY_DOWN", "下方向"},
        {"JOY_LEFT", "左方向"}, {"JOY_RIGHT", "右方向"},
        {"JOY_A", "A 键"}, {"JOY_B", "B 键"}, {"JOY_X", "X 键"},
        {"JOY_Y", "Y 键"}, {"JOY_LT", "左扳机键"}, {"JOY_RT", "右扳机键"},
        {"JOY_LB", "左肩键"}, {"JOY_RB", "右肩键"},
        {"JOY_SELECT", "选择键"}, {"JOY_START", "开始键"},
        {"JOY_MENU1", "主菜单键"}, {"JOY_MENU2", "游戏菜单键"},
        {"JOY_AXIS_LX", "左摇杆横轴"}, {"JOY_AXIS_LY", "左摇杆纵轴"},
        {"JOY_AXIS_RX", "右摇杆横轴"}, {"JOY_AXIS_RY", "右摇杆纵轴"},
        {"KEY_UP", "上方向键"}, {"KEY_DOWN", "下方向键"},
        {"KEY_LEFT", "左方向键"}, {"KEY_RIGHT", "右方向键"},
        {"KEY_A", "A 键"}, {"KEY_B", "B 键"}, {"KEY_X", "X 键"},
        {"KEY_Y", "Y 键"}, {"KEY_LT", "左扳机键"}, {"KEY_RT", "右扳机键"},
        {"KEY_LB", "左肩键"}, {"KEY_RB", "右肩键"},
        {"KEY_SELECT", "选择键"}, {"KEY_START", "开始键"},
        {"KEY_MENU1", "主菜单键"}, {"KEY_MENU2", "游戏菜单键"},
        {"TRY TO KEEP INTEGER SCALING IF ASPECT RATIO IS NOT TOO DIVERGENT", "尽量使用整数缩放；画面比例可能略有变化"},
        {"KEEP GAME ASPECT RATIO - SOME SHADERS MAY NOT RENDER CORRECTLY", "保持游戏比例；部分滤镜可能无法正确显示"},
        {"FORCE INTEGER SCALING - ASPECT RATIO MAY BE WRONG BUT SHADERS WILL RENDER CORRECTLY", "强制整数缩放；画面比例可能不正确，但滤镜可正常显示"},
        {"TIPS: PRESS MENU1 + MENU2 BUTTONS FOR IN GAME MENU...", "提示：同时按菜单键1和菜单键2打开游戏内菜单"},
        {"OFF", "关闭"}, {"ON", "开启"}, {"ALL", "全部"},
        {"NONE", "原始大小"}, {"FIT", "适配屏幕"}, {"FULL", "拉伸全屏"},
        {"AUTO", "自动"}, {"ASPECT", "保持比例"}, {"INTEGER", "整数缩放"},
        {"POINT", "最近邻"}, {"LINEAR", "线性"}, {"NEW INPUT", "设置按键"},
        {"PRESS A BUTTON", "请按下一个按键"}, {"FAVORITES", "收藏夹"},
        {"Add to favorites ?", "要添加到收藏夹吗？"},
        {"Remove from favorites ?", "要从收藏夹移除吗？"},
        {"OK", "确定"}, {"CANCEL", "取消"}, {"TITLE", "存档"},
        {"NO SAVE", "没有存档"}, {"NO PIC", "没有截图"},
        {"PRESS FIRE2 TO CANCEL", "按 B 键取消"}, {"LOAD", "读取"},
        {"SAVE", "保存"}, {"TIPS:", "提示："}, {"System: ", "平台："},
        {"Developer: ", "开发商："}, {"Editor: ", "发行商："},
        {"Date: ", "发行日期："}, {"Genre: ", "类型："},
        {"Players: ", "玩家人数："}, {"Rating: ", "评分："},
        {"Clone Of: ", "原作："}, {"File: ", "文件："}
    };
    const auto it = translations.find(text);
    return it == translations.end() ? text : it->second;
}

inline std::string translateUiOptionName(const std::string &name, const std::string &coreName) {
    if (coreName == "PNES") {
        static const std::unordered_map<std::string, std::string> pnesNames = {
            {"JOY_A", "B 键"}, {"JOY_B", "A 键"},
            {"JOY_Y", "连发 A"}, {"JOY_X", "连发 B"},
            {"JOY_LT", "A→B"}, {"JOY_RT", "A+B"},
            {"JOY_LB", "连发 A→B"}, {"JOY_RB", "连发 A+B"}
        };
        const auto it = pnesNames.find(name);
        if (it != pnesNames.end()) {
            return it->second;
        }
    }
    return translateUiText(name);
}

#endif // PEMU_UI_TRANSLATION_H
