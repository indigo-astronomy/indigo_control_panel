// Copyright (c) 2026 Rumen G.Bogdanovski
// All rights reserved.
//
// You can use this software under the terms of 'INDIGO Astronomy
// open-source license' (see LICENSE.md).
//
// THIS SOFTWARE IS PROVIDED BY THE AUTHORS 'AS IS' AND ANY EXPRESS
// OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
// WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
// ARE DISCLAIMED. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY
// DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
// DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE
// GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
// INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
// WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
// NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
// SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.


#include <cstring>
#include <indigo/indigo_names.h>
#include "multilinetext.h"


bool is_multiline_text_item(const indigo_property *property, const indigo_item *item) {
	if (!strncmp(item->name, "SCRIPT", INDIGO_NAME_SIZE) || !strncmp(item->name, "TASK", INDIGO_NAME_SIZE)) {
		return true;
	}
	//  the text tables of the scheduler, one run per line
	static const char *tables[][2] = {
		{ AGENT_SCHEDULER_HISTORY_PROPERTY_NAME, AGENT_SCHEDULER_HISTORY_ENTRIES_ITEM_NAME },
		{ AGENT_SCHEDULER_PLAN_PROPERTY_NAME, AGENT_SCHEDULER_PLAN_ENTRIES_ITEM_NAME },
		{ AGENT_SCHEDULER_TIMELINE_PROPERTY_NAME, AGENT_SCHEDULER_TIMELINE_ENTRIES_ITEM_NAME },
	};
	for (const auto& table : tables) {
		if (!strncmp(property->name, table[0], INDIGO_NAME_SIZE) && !strncmp(item->name, table[1], INDIGO_NAME_SIZE)) {
			return true;
		}
	}
	return false;
}
