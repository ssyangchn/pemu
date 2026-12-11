//
// Created by cpasjuste on 12/05/2020.
//

#include "pemu.h"
#include "ui_translation.h"
#include "cross2d/skeleton/sfml/Utf.hpp"
#include <algorithm>
#include <cmath>
#include <utility>

namespace {

    std::vector<std::string> wrapSynopsis(const std::string &text, c2d::Font *font,
                                          unsigned int characterSize, float maxWidth, float scaleX) {
        if (font == nullptr || maxWidth <= 0 || scaleX <= 0) {
            return {text};
        }

        std::vector<std::string> lines;
        std::string line;
        line.reserve(text.size());
        float lineWidth = 0;
        Uint32 previous = 0;

        auto current = text.begin();
        auto end = text.end();
        while (current < end) {
            // Some gamelist descriptions use a trailing backslash to continue
            // onto the next physical line. Ignore it before handling CR/LF.
            if (*current == '\\' && current + 1 < end &&
                (*(current + 1) == '\r' || *(current + 1) == '\n')) {
                ++current;
            }

            if (*current == '\\' && current + 1 < end && *(current + 1) == 'n') {
                current += 2;
                if (line.find_first_not_of(" \t\r") != std::string::npos) {
                    lines.emplace_back(std::move(line));
                }
                line.clear();
                lineWidth = 0;
                previous = 0;
                continue;
            }

            auto characterStart = current;
            Uint32 character = 0;
            current = c2d::Utf<8>::decode(current, end, character);

            if (character == '\n' || character == '\r') {
                if (character == '\r' && current < end && *current == '\n') {
                    ++current;
                }
                if (line.find_first_not_of(" \t\r") != std::string::npos) {
                    lines.emplace_back(std::move(line));
                }
                line.clear();
                lineWidth = 0;
                previous = 0;
                continue;
            }

            const c2d::Glyph &glyph = font->getGlyph(character, characterSize, false);
            float advance = font->getKerning(previous, character, characterSize, false) + glyph.advance;
            if (character == '\t') {
                advance = font->getGlyph(' ', characterSize, false).advance * 4;
            }

            if (lineWidth > 0 && (lineWidth + advance) * scaleX > maxWidth) {
                lines.emplace_back(std::move(line));
                line.clear();
                lineWidth = 0;
                previous = 0;
                if (character == ' ' || character == '\t') {
                    continue;
                }
                advance = font->getKerning(0, character, characterSize, false) + glyph.advance;
            }

            line.append(characterStart, current);
            lineWidth += advance;
            previous = character;
        }

        if (line.find_first_not_of(" \t\r") != std::string::npos || lines.empty()) {
            lines.emplace_back(std::move(line));
        }
        return lines;
    }
}

UIRomInfo::UIRomInfo(UiMain *u, UIRomList *uiRList, Font *fnt, int fntSize)
        : Rectangle(u->getSize()) {
    printf("UIRomInfo\n");
    main = u;
    uiRomList = uiRList;
    font = fnt;
    fontSize = fntSize;

    // synopsis box
    synoBox = new RectangleShape({16, 16});
    if (main->getSkin()->loadRectangleShape(synoBox, {"MAIN", "ROM_SYNOPSIS"})) {
        const std::vector<std::string> synopsisTree = {"MAIN", "ROM_SYNOPSIS", "TEXT"};
        const auto synopsisTextGroup = main->getSkin()->getText(synopsisTree);
        synoText = new Text("", (unsigned int) fontSize, font);
        main->getSkin()->loadText(synoText, synopsisTree);

        // Keep wrapped descriptions readable, especially with CJK glyphs that
        // visually fill the whole line box.
        const float lineGap = std::max(4.0f, (float) synoText->getCharacterSize() * 0.30f);
        const float lineHeight = font->getLineSpacing(synoText->getCharacterSize()) + lineGap;
        const size_t visibleLineCount = std::max<size_t>(1,
                (size_t) std::floor(synopsisTextGroup.rect.height / lineHeight));
        for (size_t i = 0; i < visibleLineCount; i++) {
            Text *row = i == 0 ? synoText : new Text("", synoText->getCharacterSize(), font);
            if (i > 0) {
                main->getSkin()->loadText(row, synopsisTree);
            }
            row->setOverflow(Text::Overflow::Clamp);
            row->setSizeMax(synopsisTextGroup.rect.width, lineHeight);
            row->setPosition(synopsisTextGroup.rect.left,
                             synopsisTextGroup.rect.top + (float) i * lineHeight);
            synoBox->add(row);
            synopsisRows.push_back(row);
        }
        Rectangle::add(synoBox);
    } else {
        delete (synoBox);
    }

    // info box
    infoBox = new RectangleShape({16, 16});
    if (main->getSkin()->loadRectangleShape(infoBox, {"MAIN", "ROM_INFOS"})) {
        systemText = addInfoBoxText({"MAIN", "ROM_INFOS", "SYSTEM_TEXT"});
        developerText = addInfoBoxText({"MAIN", "ROM_INFOS", "DEVELOPER_TEXT"});
        editorText = addInfoBoxText({"MAIN", "ROM_INFOS", "EDITOR_TEXT"});
        dateText = addInfoBoxText({"MAIN", "ROM_INFOS", "DATE_TEXT"});
        genreText = addInfoBoxText({"MAIN", "ROM_INFOS", "GENRE_TEXT"});
        playersText = addInfoBoxText({"MAIN", "ROM_INFOS", "PLAYERS_TEXT"});
        ratingText = addInfoBoxText({"MAIN", "ROM_INFOS", "RATING_TEXT"});
        cloneofText = addInfoBoxText({"MAIN", "ROM_INFOS", "CLONEOF_TEXT"});
        filenameText = addInfoBoxText({"MAIN", "ROM_INFOS", "FILENAME_TEXT"});
        Rectangle::add(infoBox);
    } else {
        delete (infoBox);
    }

    // preview box
    previewBox = new SkinnedRectangle(main, {"SKIN_CONFIG", "MAIN", "ROM_IMAGE"});
    Rectangle::add(previewBox);

#ifdef __MPV__
    main->getIo()->create(main->getIo()->getDataPath() + "mpv");
    mpv = new Mpv(main->getIo()->getDataPath() + "mpv", true);
    mpvTexture = new MpvTexture({previewBox->getSize().x, previewBox->getSize().y}, mpv);
    mpvTexture->setOrigin(previewBox->getOrigin());
    mpvTexture->setPosition(previewBox->getPosition());
    mpvTexture->setAlpha(0);
    mpvTexture->setVisibility(Visibility::Hidden);
    mpvTexture->add(new TweenAlpha(0, 255, 0.3f, TweenLoop::None, TweenState::Playing));
    Rectangle::add(mpvTexture);
#endif
}

Text *UIRomInfo::addInfoBoxText(const std::vector<std::string> &tree) {
    Text *text = new Text("", (unsigned int) fontSize, font);
    if (main->getSkin()->loadText(text, tree)) {
        infoBox->add(text);
    } else {
        delete text;
        text = nullptr;
    }
    return text;
}

void UIRomInfo::showText(Text *text, const std::string &msg) {
    if (text != nullptr) {
        text->setString(msg);
        text->setVisibility(Visibility::Visible);
    }
}

void UIRomInfo::hideText(Text *text) {
    if (text != nullptr) {
        text->setVisibility(Visibility::Hidden);
        text->setString("");
    }
}

void UIRomInfo::updateSynopsisRows() {
    if (synopsisRows.empty()) {
        return;
    }

    for (size_t i = 0; i < synopsisRows.size(); i++) {
        if (synopsisOffset + i < synopsisLines.size()) {
            synopsisRows[i]->setString(synopsisLines[synopsisOffset + i]);
            synopsisRows[i]->setVisibility(Visibility::Visible);
        } else {
            synopsisRows[i]->setString("");
            synopsisRows[i]->setVisibility(Visibility::Hidden);
        }
    }
}

void UIRomInfo::onUpdate() {
    const size_t maxOffset = synopsisLines.size() > synopsisRows.size() ?
                             synopsisLines.size() - synopsisRows.size() : 0;
    if (isVisible() && maxOffset > 0 &&
        synopsisScrollClock.getElapsedTime().asMilliseconds() >= 3000) {
        synopsisOffset = synopsisOffset >= maxOffset ? 0 : synopsisOffset + 1;
        updateSynopsisRows();
        synopsisScrollClock.restart();
    }
    Rectangle::onUpdate();
}

bool UIRomInfo::loadVideo(const Game &game) {
#ifdef __MPV__
    int res = -1;
    std::string videoPath = uiRomList->getPreview(game, UIRomList::PreviewType::Vid);
    if (!videoPath.empty()) {
        res = mpv->load(videoPath, Mpv::LoadType::Replace, "loop=yes");
        if (res == 0) {
            mpvTexture->setLayer(1);
            mpvTexture->setVisibility(Visibility::Visible, true);
            if (texture != nullptr) {
                texture->setVisibility(Visibility::Hidden, true);
            }
        }
    }
    if (res != 0) {
        if (mpvTexture->isVisible()) {
            mpvTexture->setVisibility(Visibility::Hidden, true);
        }
        mpv->stop();
    }
#endif
    return true;
}

bool UIRomInfo::loadTexture(const Game &game) {
    std::string path = game.path.empty() ? "" : uiRomList->getPreview(game, UIRomList::PreviewType::Tex);
    // set image
    if (!path.empty()) {
        delete (texture);
        texture = new C2DTexture(path);
        texture->setOrigin(Origin::Center);
        texture->setPosition(Vector2f(previewBox->getSize().x / 2, previewBox->getSize().y / 2));
        float tex_scaling = std::min(
                previewBox->getSize().x / (float) texture->getTextureRect().width,
                previewBox->getSize().y / (float) texture->getTextureRect().height);
        texture->setScale(tex_scaling, tex_scaling);
        texture->setAlpha(0);
        texture->add(new TweenAlpha(0, 255, 0.3f, TweenLoop::None, TweenState::Playing));
        previewBox->add(texture);
    } else {
        if (texture && texture->isVisible()) {
            texture->setVisibility(Visibility::Hidden, true);
        }
        return false;
    }

    return true;
}

void UIRomInfo::load(const Game &game) {
    if (game.id <= 0) {
        // try to load title/preview texture even if game is not in DB
        loadTexture(game);
        hideText(systemText);
        hideText(developerText);
        hideText(editorText);
        hideText(dateText);
        hideText(genreText);
        hideText(playersText);
        hideText(ratingText);
        hideText(cloneofText);
        hideText(filenameText);
#if __MPV__
        mpvTexture->setVisibility(Visibility::Hidden, true);
        mpv->stop();
#endif
    } else {
        printf("UIRomInfo::load(%s)\n", game.name.c_str());
        // load title/preview texture
        loadTexture(game);
        showText(systemText, translateUiText("System: ") + game.system.name);
        showText(developerText, translateUiText("Developer: ") + game.developer.name);
        showText(editorText, translateUiText("Editor: ") + game.editor.name);
        showText(dateText, translateUiText("Date: ") + game.date);
        showText(genreText, translateUiText("Genre: ") + game.genre.name);
        showText(playersText, translateUiText("Players: ") + game.players);
        showText(ratingText, translateUiText("Rating: ") + std::to_string(game.rating));
        showText(cloneofText, translateUiText("Clone Of: ") +
                              (game.cloneOf.empty() ? std::string("无") : game.cloneOf));
        showText(filenameText, translateUiText("File: ") + game.path);
    }

    // Descriptions from gamelist.xml are useful even when the entry has no
    // ScreenScraper/database ID.
    if (synoText) {
        const auto synopsisText = main->getSkin()->getText({"MAIN", "ROM_SYNOPSIS", "TEXT"});
        synopsisLines = wrapSynopsis(game.synopsis, font, synoText->getCharacterSize(),
                                     synopsisText.rect.width, synoText->getScale().x);
        synopsisOffset = 0;
        updateSynopsisRows();
        synopsisScrollClock.restart();
    }
}

UIRomInfo::~UIRomInfo() {
    printf("~UIRomInfo\n");
#ifdef __MPV__
    delete (mpv);
#endif
}
