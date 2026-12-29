#ifndef __D3D12DEBUG_INL__
#define __D3D12DEBUG_INL__

const std::vector<DebugLineVertex>& D3D12Debug::GetDebugLineVertices() const noexcept { return mDebugLineVertices; }

void D3D12Debug::ClearDebugLines() noexcept { mDebugLineVertices.clear(); }

void D3D12Debug::AddDebugCollisionShape(const DebugColliderShape& shape) { mDebugColliderShapes.push_back(shape); }

void D3D12Debug::ClearDebugCollisionShapes() noexcept { mDebugColliderShapes.clear(); }

#endif // __D3D12DEBUG_INL__