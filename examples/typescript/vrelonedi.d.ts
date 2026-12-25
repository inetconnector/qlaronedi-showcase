/** VrelonEDI TypeScript / WASM API Definitions */
export type VrelonEdiEventName = "segment_adding" | "segment_added" | "property_changed" | "before_serialize" | "after_serialize";

export interface EdiSession {
  readonly version: string;
  on(event: VrelonEdiEventName, handler: (payload: Record<string, unknown>) => boolean | void): void;
  setProperty(key: string, value: string): void;
  addSegment(segment: string): void;
  toEdifact(): string;
  close(): void;
}
