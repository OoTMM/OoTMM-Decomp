import type { Monitor, Options } from '@ootmm/core';
import type { LogicResult } from '@ootmm/logic';

import { resolveMmAgeRequirements } from '@ootmm/core';
import { logic } from '@ootmm/logic';

export async function generateSeed(monitor: Monitor, opts: Options): Promise<LogicResult> {
  await resolveMmAgeRequirements(opts.settings, opts.seed);
  return logic(monitor, opts);
}
