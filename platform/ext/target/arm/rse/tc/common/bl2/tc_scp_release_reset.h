/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef TC_SCP_RELEASE_RESET_H
#define TC_SCP_RELEASE_RESET_H

/**
 * \brief Release the SCP core from reset
 *
 * \return 0 on success, driver error code on failure
 */
int tc_scp_release_reset(void);

#endif /* TC_SCP_RELEASE_RESET_H */
