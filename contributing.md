# Contributing to Trusted Firmware M

Contributions to TF-M project need to follow the process below.

`Note` Please contact [Maintainers](./maintainers.md) for any questions.

- Subscribe to TF-M [mailing-list](https://lists.trustedfirmware.org/mailman/listinfo/tf-m) if not subscribed already.
- Refer to the [Roadmap](https://developer.trustedfirmware.org/w/tf_m/planning/) or send a mail to the [mailing-list](mailto:tf-m@lists.trustedfirmware.org) to check if this work is already planned/progressed elsewhere.
 - Create a task in [https://developer.trustedfirmware.org/maniphest/](https://developer.trustedfirmware.org/maniphest/), put as many details as possible in the description. Add "Trusted Firmware M" in the 'Tags' field.
- For non-trivial changes, create a design under [https://developer.trustedfirmware.org/w/tf_m/design/](https://developer.trustedfirmware.org/w/tf_m/design/) using 'New Document' button. Update the design link in the ticket.
- Send a mail to the TF-M developer [mailing-list](mailto:tf-m@lists.trustedfirmware.org) to notify maintainers and reviewers about the proposal. Allow time for feedback from other contributors.
- After the design has been accepted by maintainer(s), a corresponding patch should be posted; follow guidelines below.
-- Clone the TF-M code on your own machine from
  [http://git.trustedfirmware.org/trusted-firmware-m.git](http://git.trustedfirmware.org/trusted-firmware-m.git)
-- Follow the [Coding Guidelines](docs/coding_guide.md) for the TF-M project.
-- Make your changes in logical chunks to help reviewers.
-- Update documentation in docs/ folder if needed.
-- Test your changes and add details to the commit description.
-- The code is accepted under [DCO](./dco.txt), Developer Certificate of Origin, so you must add following fields to your commit description.
	```
    Author: Full Name <email address>
    Signed-off-by: Full Name <email address>

    Note: Sign off authority needs to adhere to the [DCO](./dco.txt) rules.
	```
	-- You may add other fields in the commit message.
-- Submit your patch for review-
 ```
git push ssh://review.trustedfirmware.org:29418/trusted-firmware-m.git  HEAD:refs/for/master
```

- Add relevant [Maintainers](./maintainers.md) for reviewing the patch. Also send a mail to  [mailing-list](mailto:tf-m@lists.trustedfirmware.org) to notify all the contributors about the change.
- You may be asked to provide further details or make additional changes.
- You can discuss further with maintainer(s) by directly over email if necessary.
- Once the change is approved by maintainers, the patch will be merged by the maintainer.
- Mark the task as 'resolved' after patch is merged.

--------------

*Copyright (c) 2017-2019, Arm Limited. All rights reserved.*
