
#pragma once

#include "sparta/simulation/Resource.hpp"

#include "MSS.hpp"
#include "GenericSoCDevice.hpp"

namespace olympia_mss
{
    //! MSS factory class.  Don't create MSS without it
    class MSSFactory : public sparta::ResourceFactory<MSS, MSS::MSSParameterSet>
    {
    public:
        void onConfiguring(sparta::ResourceTreeNode* node) override;
        void bindLate(sparta::TreeNode* node) override;
        void deleteSubtree(sparta::ResourceTreeNode*) override;

        ~MSSFactory() = default;

    private:
        // The order of these two members is VERY important: you
        // must destroy the tree nodes _before_ the factory since
        // the factory is used to destroy the nodes!
        GenericSoCDeviceFactory soc_dev_fact_;
        std::vector<std::unique_ptr<sparta::ResourceTreeNode>> soc_devs_tns_;
    };

}
