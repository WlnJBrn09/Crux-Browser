/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_SIGNIN_INTERNAL_IDENTITY_MANAGER_CRUX_PRIMARY_ACCOUNT_MUTATOR_IMPL_H_
#define CRUX_COMPONENTS_SIGNIN_INTERNAL_IDENTITY_MANAGER_CRUX_PRIMARY_ACCOUNT_MUTATOR_IMPL_H_

#include "components/signin/internal/identity_manager/primary_account_mutator_impl.h"

namespace signin {

class CruxPrimaryAccountMutatorImpl : public PrimaryAccountMutatorImpl {
 public:
  CruxPrimaryAccountMutatorImpl(AccountTrackerService* account_tracker,
                                 PrimaryAccountManager* primary_account_manager,
                                 PrefService* pref_service,
                                 SigninClient* signin_client);
  ~CruxPrimaryAccountMutatorImpl() override;

  bool ClearPrimaryAccount(
      signin_metrics::ProfileSignout source_metric) override;
};

}  //  namespace signin

#endif  // CRUX_COMPONENTS_SIGNIN_INTERNAL_IDENTITY_MANAGER_CRUX_PRIMARY_ACCOUNT_MUTATOR_IMPL_H_
