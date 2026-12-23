#include "scenePass.hpp"

#include "pipeline/descriptor.hpp"
#include "pipeline/graphicsPipeline.hpp"
#include "renderer/renderTarget.hpp"
#include "renderer/swapChain.hpp"
#include "scene/mesh.hpp"
#include "utils/vulkanUtils.hpp"

void ScenePass::initialize(SwapChain& swapChain,
                           RenderTarget& renderTarget,
                           GraphicsPipeline& graphicsPipeline,
                           Descriptor& descriptor,
                           Mesh& mesh) {
    this->swapChain = &swapChain;
    this->renderTarget = &renderTarget;
    this->graphicsPipeline = &graphicsPipeline;
    this->descriptor = &descriptor;
    this->mesh = &mesh;
}

void ScenePass::record(vk::raii::CommandBuffer& commandBuffer, uint32_t imageIndex, uint32_t frameIndex) {
    vk::Extent2D extent = swapChain->getExtent();

    commandBuffer.begin({});

    // Before starting rendering, transition the swapchain image to vk::ImageLayout::eColorAttachmentOptimal
    vulkanUtils::transitionImageLayout(
        commandBuffer,
        swapChain->getImage(imageIndex),
        vk::ImageLayout::eUndefined,
        vk::ImageLayout::eColorAttachmentOptimal,
        {},                                                        // srcAccessMask (no need to wait for previous operations)
        vk::AccessFlagBits2::eColorAttachmentWrite,                // dstAccessMask
        vk::PipelineStageFlagBits2::eColorAttachmentOutput,        // srcStage
        vk::PipelineStageFlagBits2::eColorAttachmentOutput,        // dstStage
        vk::ImageAspectFlagBits::eColor,
        1                                                          // mipLevels
    );
    // Transition depth image to depth attachment optimal layout
    vulkanUtils::transitionImageLayout(
        commandBuffer,
        *renderTarget->getDepthImage(),
        vk::ImageLayout::eUndefined,
        vk::ImageLayout::eDepthAttachmentOptimal,
        vk::AccessFlagBits2::eDepthStencilAttachmentWrite,
        vk::AccessFlagBits2::eDepthStencilAttachmentWrite,
        vk::PipelineStageFlagBits2::eEarlyFragmentTests | vk::PipelineStageFlagBits2::eLateFragmentTests,
        vk::PipelineStageFlagBits2::eEarlyFragmentTests | vk::PipelineStageFlagBits2::eLateFragmentTests,
        vk::ImageAspectFlagBits::eDepth,
        1);
    // Transition the multisampled color image to vk::ImageLayout::eColorAttachmentOptimal
    vulkanUtils::transitionImageLayout(
        commandBuffer,
        *renderTarget->getColorImage(),
        vk::ImageLayout::eUndefined,
        vk::ImageLayout::eColorAttachmentOptimal,
        vk::AccessFlagBits2::eColorAttachmentWrite,
        vk::AccessFlagBits2::eColorAttachmentWrite,
        vk::PipelineStageFlagBits2::eColorAttachmentOutput,
        vk::PipelineStageFlagBits2::eColorAttachmentOutput,
        vk::ImageAspectFlagBits::eColor,
        1);

    vk::ClearValue clearColor = vk::ClearColorValue(0.0f, 0.0f, 0.0f, 1.0f);
    vk::ClearValue clearDepth = vk::ClearDepthStencilValue(1.0f, 0);
    // Color attachment (multisampled) with resolve attachment
    vk::RenderingAttachmentInfo colorAttachmentInfo = {
        .imageView          = *renderTarget->getColorImageView(),
        .imageLayout        = vk::ImageLayout::eColorAttachmentOptimal,
        .resolveMode        = vk::ResolveModeFlagBits::eAverage,
        .resolveImageView   = *swapChain->getImageView(imageIndex),
        .resolveImageLayout = vk::ImageLayout::eColorAttachmentOptimal,
        .loadOp             = vk::AttachmentLoadOp::eClear,
        .storeOp            = vk::AttachmentStoreOp::eStore,
        .clearValue         = clearColor};
    vk::RenderingAttachmentInfo depthAttachmentInfo = {
        .imageView   = *renderTarget->getDepthImageView(),
        .imageLayout = vk::ImageLayout::eDepthAttachmentOptimal,
        .loadOp      = vk::AttachmentLoadOp::eClear,
        .storeOp     = vk::AttachmentStoreOp::eDontCare,
        .clearValue  = clearDepth};

    vk::RenderingInfo renderingInfo = {
        .renderArea           = {.offset = {0, 0}, .extent = extent},
        .layerCount           = 1,
        .colorAttachmentCount = 1,
        .pColorAttachments    = &colorAttachmentInfo,
        .pDepthAttachment     = &depthAttachmentInfo};

    commandBuffer.beginRendering(renderingInfo);

    // drawing commands
    commandBuffer.bindPipeline(vk::PipelineBindPoint::eGraphics, *graphicsPipeline->getPipeline());
    commandBuffer.setViewport(0, vk::Viewport(0.0f, static_cast<float>(extent.height), static_cast<float>(extent.width), -static_cast<float>(extent.height), 0.0f, 1.0f));   // minDepth = 0.0f, maxDepth = 1.0f
    commandBuffer.setScissor(0, vk::Rect2D(vk::Offset2D(0, 0), extent));
    mesh->bind(commandBuffer);

    commandBuffer.bindDescriptorSets(vk::PipelineBindPoint::eGraphics, *graphicsPipeline->getLayout(), 0, *descriptor->getSet(frameIndex), nullptr);

    commandBuffer.drawIndexed(mesh->getIndexCount(), 1, 0, 0, 0);

    commandBuffer.endRendering();

    // After rendering, transition the swapchain image to vk::ImageLayout::ePresentSrcKHR
    vulkanUtils::transitionImageLayout(
        commandBuffer,
        swapChain->getImage(imageIndex),
        vk::ImageLayout::eColorAttachmentOptimal,
        vk::ImageLayout::ePresentSrcKHR,                        // ready for present
        vk::AccessFlagBits2::eColorAttachmentWrite,             // srcAccessMask
        {},                                                     // dstAccessMask
        vk::PipelineStageFlagBits2::eColorAttachmentOutput,     // srcStage
        vk::PipelineStageFlagBits2::eBottomOfPipe,              // dstStage
        vk::ImageAspectFlagBits::eColor,
        1                                                       // mipLevels
    );

    commandBuffer.end();
}
