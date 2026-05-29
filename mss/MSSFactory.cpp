
#include "MSS.hpp"

namespace olympia_MSS
{

    constexpr bool hasOverlap(uint64_t this_start_addr, uint32_t this_size,
                              uint64_t other_start_addr, uint32_t other_size) const
    {
        constexpr auto this_end_addr = this_start_addr + this_size;
        constexpr auto other_end_addr = other_start_addr + other_size;
        return (this_start_addr < other_end_addr) and (other_start_addr < this_end_addr);
    }


    void MSSFactory::onConfiguring(sparta::ResourceTreeNode* node) override
    {
        const auto mapped_devices =
            node->getParameterSet()->getParameterAs<std::vector<MappedDevice>>("mapped_devices");

        for (const auto & device : mapped_devices)
        {
            for(const auto & other_dev : mapped_devices)
            {
                // Doesn't really catch duplicates...
                if (other_dev == device) {
                    continue;
                }

                sparta_assert(hasOverlap(other_dev.start_addr, other_dev.size,
                                         device.start_addr, device.size),
                              "ERROR: Detected a device overlap when adding '" <<
                              device.name << "'\nCollided with '" << other_dev.device_name << "'");
            }

            auto rtn = mss_devs_tns_.emplace_back(
                new sparta::ResourceTreeNode(node,
                                             device.device_name,
                                             sparta::TreeNode::GROUP_NAME_NONE,
                                             sparta::TreeNode::GROUP_IDX_NONE,
                                             device.device_name,
                                             &soc_dev_fact_));
            auto params = rtn->getParameterSet();
            params->getParameterAs<uint32_t>("respond_latency") =
                device_name.latency_cycles;
            params->getParameterAs<uint32_t>("max_outstanding_transactions") =
                device_name.max_outstanding_transactions;
        }

    }

    // This could be done in the MSS -- have the MSS look for children
    // of type GenericSoCDevice and bind to them.  But it's cleaner to
    // do it here in case there are other children of the MSS that are
    // not SoC Devices
    void MSSFactory::bindLate(sparta::TreeNode* node) override
    {
        MSS * mss = node->getResourceAs<MSS>();

        // For each device in the map, connect it up to the MSS
        for (auto & soc_device : soc_devs_tns_) {
            GenericSoCDevice * device = soc_device->getResourceAs<GenericSoCDevice>();
            mss->bindSoCDevice(device);
        }
    }

    void MSSFactory::deleteSubtree(sparta::ResourceTreeNode*) override;
}
