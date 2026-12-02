import type { BaseGame, BaseManifest } from '@ootmm/game';

export type RandoFileSystemMetadata = {
  /* Where the packer patches the `loader` file */
  loader: BaseManifest['loader'];
  /* In the loader's GameConfig order */
  games: BaseGame[];
};

export type RandoFile = {
  id: number;
  name: string;
  data: Uint8Array;
  compressed: boolean;
};

export class RandoFileSystem {
  public files: RandoFile[] = [];
  public meta: RandoFileSystemMetadata;

  constructor(meta: RandoFileSystemMetadata) {
    this.meta = meta;
  }

  addFile(file: RandoFile) {
    this.files.push(file);
  }

  deleteFile(name: string) {
    this.files = this.files.filter((f) => f.name !== name);
  }

  findFile(name: string) {
    return this.files.find((f) => f.name === name);
  }
}
