/*
 * Copyright (c) 2022, Luke Wilde <lukew@serenityos.org>
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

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

    (void)Web::parse_css_stylesheet(Web::CSS::Parser::ParsingParams {}, { data, size });
    return 0;
}
