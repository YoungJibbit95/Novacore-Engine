#pragma once
#include "assets/CostVariants.hpp"
#include "assets/AssetBrowserReplacement.hpp"
#include "document/CostSelection.hpp"
#include "ui/studio/StudioCost.hpp"
#include "ui/studio/StudioUi.hpp"

namespace novacore::editor::cost {

// Scores refer to the last submitted World camera and the dock it rendered
// into. Moving the camera, including in A/B, invalidates both scores together.
inline bool sameView(const View& a,const View& b) {
    const auto& x=a.camera;
    const auto& y=b.camera;
    return a.width==b.width&&a.height==b.height&&a.region.x==b.region.x&&a.region.y==b.region.y&&
        a.region.w==b.region.w&&a.region.h==b.region.h&&x.position.x==y.position.x&&
        x.position.y==y.position.y&&x.position.z==y.position.z&&x.pitchDegrees==y.pitchDegrees&&
        x.yawDegrees==y.yawDegrees&&x.rollDegrees==y.rollDegrees&&x.verticalFovDegrees==y.verticalFovDegrees&&
        x.nearPlane==y.nearPlane&&x.farPlane==y.farPlane;
}

struct StudioCostController {
    StudioCost panel;
    bool comparing=false;
    std::uint64_t submitted{};

    void close() {
        panel.open=false;
        comparing=false;
        cached=false;
        submitted=0;
        notice.clear();
    }

    bool draw(EditorSession& e,const AssetBrowser& browser,WorldMeshResources& resources,
              const View& view,StudioPanelState& panels,StudioFrame& frame,bool enabled) {
        if (!panel.open) return false;
        resources.refresh(browser,e);
        const auto* trial=resources.replacement();
        if (comparing&&!trial) {
            comparing=false;
            notice="The selection, map or catalog changed. Preview cancelled.";
            cached=false;
        }
        if (trial&&!comparing) { close(); return false; }
        const bool changed=!cached||owner!=&e||generation!=e.documentGeneration||revision!=e.revision||
            catalog!=&browser||catalogRevision!=browser.catalogRevision();
        if (changed||!sameView(last,view)||e.drag||e.numericRow) {
            before=estimate(e.doc,browser,resources,view);
            if (trial) after=estimate(e.doc,browser,resources,view,trial);
            last=view;
        }
        if (changed||selection!=e.selectionVersion()) {
            const auto* object=e.object();
            const auto* mesh=object?std::get_if<world::WorldMeshInstance>(&object->data):nullptr;
            active=mesh?mesh->assetId:std::string{};
            panel.reflectSelection(e.selected);
            selected=0;
            if (mesh) for (const auto& o:e.doc.objects) {
                if (!e.selectionRank(o.id)) continue;
                const auto* m=std::get_if<world::WorldMeshInstance>(&o.data);
                if (m&&m->assetId==active) ++selected;
            }
            options=variants(browser,resources,active);
            if (selection!=e.selectionVersion()) notice.clear();
            selection=e.selectionVersion();
            owner=&e;
            generation=e.documentGeneration;
            revision=e.revision;
            catalog=&browser;
            catalogRevision=browser.catalogRevision();
        }
        cached=!e.drag&&!e.numericRow;
        const bool ready=trial&&resources.showingReplacement()&&submitted==ticket;
        Panel state{view,before,trial?&after:nullptr,resources.showingReplacement(),ready,enabled,
                    !e.projectMapSource,
                    active,trial?trial->target():std::string{},selected,options,notice};
        if (trial) for (const auto& item:before.items)
            if (item.asset==active&&e.selectionRank(item.id)) ++state.selectedInView;
        const auto command=panel.draw(state,panels);
        if (!panel.open) {
            if (comparing) cancel(e,resources);
            close();
            return true;
        }
        if (comparing&&resources.showingReplacement()) frame.costPreview=ticket;
        if (!enabled||command.action==Action::None) return false;
        notice.clear();
        if (trial) {
            switch (command.action) {
            case Action::Before:
                resources.showReplacement(false);
                submitted=frame.costPreview=0;
                break;
            case Action::After:
                resources.showReplacement(true);
                frame.costPreview=++ticket;
                break;
            case Action::Apply:
                if (!ready) break;
                notice=checkVariant(browser,resources,active);
                if (!notice.empty()) { e.status=notice; break; }
                if (!applyReviewedReplacement(resources,browser,e,MovementChoice::KeepBlockingState)) {
                    notice=e.status;
                    break;
                }
                comparing=cached=false;
                submitted=frame.costPreview=0;
                break;
            case Action::Cancel:
                cancel(e,resources);
                frame.costPreview=0;
                break;
            default: break;
            }
            return true;
        }
        switch (command.action) {
        case Action::Pick:
            e.select(command.id);
            break;
        case Action::Inspect:
            if (state.canInspect&&!resources.textureTrial()&&!active.empty()&&selected&&command.id==e.selected) {
                close();
                panels.inspectSurface=true;
            }
            break;
        case Action::Focus:
            if (e.selected==command.id) panels.frameSelectionRequested=true;
            break;
        case Action::Group:
            if (!selectGroup(e,command.id)) notice=e.status;
            break;
        case Action::Visible:
        case Action::All:
            if (!selectInstances(e,command.id,command.action==Action::Visible?&before:nullptr)) notice=e.status;
            break;
        case Action::Preview:
            if (active.empty()||!selected||std::ranges::find(options,command.id,&Option::asset)==options.end()) {
                notice="Select a mesh and a matching catalog variant.";
                break;
            }
            if (!resources.previewReplacement(browser,e,command.id,active)) {
                notice=e.status;
                break;
            }
            comparing=true;
            submitted=0;
            frame.costPreview=++ticket;
            if (const auto reason=checkVariant(browser,resources,active);!reason.empty()) {
                cancel(e,resources);
                notice=e.status=reason;
                frame.costPreview=0;
                break;
            }
            after=estimate(e.doc,browser,resources,view,resources.replacement());
            break;
        default: break;
        }
        return true;
    }
private:
    View last{};
    Report before,after;
    std::vector<Option> options;
    std::string active,notice;
    std::size_t selected{},catalogRevision{};
    const EditorSession* owner{};
    const AssetBrowser* catalog{};
    bool cached=false;
    std::uint64_t generation{},revision{},selection{},ticket{};

    void cancel(EditorSession& e,WorldMeshResources& resources) {
        resources.cancelReplacement();
        comparing=cached=false;
        submitted=0;
        e.status="Variant preview cancelled.";
    }
};
} // namespace novacore::editor::cost
