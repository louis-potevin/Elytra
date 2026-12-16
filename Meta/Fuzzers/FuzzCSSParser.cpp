/*
 * Copyright (c) 2022, Luke Wilde <lukew@serenityos.org>
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include <AK/Utf16String.h>
#include <LibWeb/Bindings/MainThreadVM.h>
#include <LibWeb/CSS/Parser/Parser.h>
#include <LibWeb/CSS/StyleSheetState.h>
#include <LibWeb/Platform/EventLoopPlugin.h>

// NB: This must not run in a global constructor, as the GC heap is set up by static initializers in other translation
//     units, which may run after ours.
static void initialize_once()
{
    static bool initialized = [] {
        Web::Platform::EventLoopPlugin::install(*new Web::Platform::EventLoopPlugin);
        Web::Bindings::initialize_agent(Web::HTML::AgentType::SimilarOriginWindow);
        return true;
    }();
    (void)initialized;
}

extern "C" int LLVMFuzzerTestOneInput(uint8_t const* data, size_t size)
{
    AK::set_debug_enabled(false);
    initialize_once();

    // NB: Style sheets from the web reach the parser decoded, as UTF-16 that may hold replacement characters.
    auto css = Utf16String::from_utf8_with_replacement_character({ data, size });
    (void)Web::parse_css_stylesheet(Web::CSS::Parser::ParsingParams {}, css.utf16_view());
    return 0;
}
