//// TODO experiment with a cascade pipeline using the use-case of the Physics broadphase taking 
//// multiple AABB world bound and producing collision pairs via the creation of a quad tree.
//#include "common.h"
////#include "Tasks/Task.h"
//
//struct CoLocalTransform : public Ni::NodeComponent
//{
//	FTransform3f Value;
//};
//
//struct CoWorldTransform : public Ni::NodeComponent
//{
//	FTransform3f Value;
//};
//
//struct CoVertexPosition : public Ni::NodeComponent
//{
//	FVector3f Value;
//};
//
//struct CoWorldBounds : public Ni::NodeComponent
//{
//	FBox3f Value;
//};
//struct CoChunkWorldBounds : public Ni::ChunkComponent
//{
//	FBox3f Value;
//};
//
//struct CoLocalBounds : public Ni::NodeComponent
//{
//	FBox3f Value;
//};
//struct CoChunkLocalBounds : public Ni::ChunkComponent
//{
//	FBox3f Value;
//};
//struct CoConvexHull : public Ni::NodeComponent
//{
//	FBox3f Bounds;
//};
//
//struct CoChunkConvexHull : public Ni::ChunkComponent
//{
//	FBox3f Bounds;
//};
//
//struct FTaskJob
//{
//	UE::Tasks::FTask Task;
//
//};
//struct BroadPhaseItem
//{
//	FBox3f Bounds;
//	BroadPhaseItem(FBox3f bounds)
//		: Bounds(bounds)
//	{ }
//};
//struct BroadPhaseBin
//{
//	TArray<BroadPhaseItem> Items;
//	void Add(const BroadPhaseItem& item)
//	{
//
//	}
//	void Flush()
//	{
//
//	}
//};
//struct ComputeChunkWorldBoundsFromTransforms
//{
//public:
//	CoWorldTransform* WorldTransform;
//	CoChunkWorldBounds* WorldBounds;
//
//	template<typename T>
//	bool Requirements(T req)
//	{
//		if (!req.Component(WorldTransform)) return false;
//		if (!req.Component(WorldBounds)) return false;
//		return true;
//	}
//
//	void Execute(int count)const
//	{
//		if (count == 0)
//		{
//			WorldBounds->Value = FBox3f(FVector3f::Zero(), FVector3f::Zero());
//			return;
//		}
//		auto firstPoint = WorldTransform[0].Value.GetTranslation();
//		FBox3f bounds(firstPoint, firstPoint);
//		for (int i = 1; i < count; ++i)
//		{
//			auto point = WorldTransform[i].Value.GetTranslation();
//			bounds.Min = std::min(point, bounds.Min);
//			bounds.Max = std::max(point, bounds.Max);
//		}
//		WorldBounds->Value = bounds;
//	}
//};
//
//template<typename TAlgoComputeWorldChunkBounds>
//struct AddWorldChunkBoundsToBroadPhase
//{
//public:
//	using AlgoComputeWorldChunkBounds_t = TAlgoComputeWorldChunkBounds;
//
//	AlgoComputeWorldChunkBounds_t AlgoComputeWorldChunkBounds;
//	BroadPhaseBin* OutputBroadPhaseBin;
//
//	AddWorldChunkBoundsToBroadPhase(BroadPhaseBin* broadPhaseBin)
//		: OutputBroadPhaseBin(broadPhaseBin)
//	{}
//
//	template<typename T>
//	bool Requirements(T req)
//	{
//		if (!AlgoComputeWorldChunkBounds.Requirements(req)) return false;
//		return true;
//	}
//
//	void Execute(int count)const
//	{
//		AlgoComputeWorldChunkBounds.Execute(count);
//		OutputBroadPhaseBin->Add(BroadPhaseItem(AlgoComputeWorldChunkBounds.WorldBounds->Value));
//	}
//};
//
//
//struct ComputeWorldBoundsFromTransformConvexHull
//{
//public:
//	CoWorldTransform* WorldTransform;
//	CoConvexHull* ConvexHull;
//	CoWorldBounds* WorldBounds;
//
//
//	template<typename T>
//	bool Requirements(T req)
//	{
//		if (!req.Component(WorldTransform)) return false;
//		if (!req.Component(ConvexHull)) return false;
//		if (!req.Component(WorldBounds)) return false;
//		return true;
//	}
//
//	void Execute(Ni::NodeIndex nodeIndex)const
//	{
//		WorldBounds[nodeIndex].Value = ConvexHull[nodeIndex].Bounds.TransformBy(WorldTransform[nodeIndex].Value);
//	}
//	void Execute(Ni::NodeCount count)const
//	{
//		for (auto i = 0; i < count; ++i)
//		{
//			Execute(Ni::NodeIndex(i));
//		}
//	}
//};
//
//struct ComputeWorldBoundsFromTransformChunkConvexHull
//{
//public:
//	CoWorldTransform* WorldTransform;
//	CoChunkConvexHull* ChunkConvexHull;
//	CoWorldBounds* WorldBounds;
//
//
//	template<typename T>
//	bool Requirements(T req)
//	{
//		if (!req.Component(WorldTransform)) return false;
//		if (!req.Component(ChunkConvexHull)) return false;
//		if (!req.Component(WorldBounds)) return false;
//		return true;
//	}
//
//	void Execute(Ni::NodeIndex nodeIndex)const
//	{
//		WorldBounds[nodeIndex].Value = ChunkConvexHull->Bounds.TransformBy(WorldTransform[nodeIndex].Value);
//	}
//	void Execute(Ni::NodeCount count)const
//	{
//		for (auto i = 0; i < count; ++i)
//		{
//			Execute(Ni::NodeIndex(i));
//		}
//	}
//};
//
//template<typename TAlgoComputeWorldBounds>
//struct AddWorldBoundsToBroadPhase
//{
//public:
//	using AlgoComputeWorldBounds_t = TAlgoComputeWorldBounds;
//	using BroadPhaseBin_t = TArray<BroadPhaseItem>;
//
//	AlgoComputeWorldBounds_t AlgoComputeWorldBounds;
//	BroadPhaseBin_t* BroadPhaseBin;
//
//	AddWorldBoundsToBroadPhase(BroadPhaseBin_t* broadPhaseBin)
//		: BroadPhaseBin(broadPhaseBin)
//	{
//	}
//
//	template<typename T>
//	bool Requirements(T req)
//	{
//		if (!AlgoComputeWorldBounds.Requirements(req)) return false;
//		return true;
//	}
//
//	void Execute(Ni::NodeIndex nodeIndex)const
//	{
//		AlgoComputeWorldBounds.Execute(nodeIndex);
//		BroadPhaseBin->Add(BroadPhaseItem(AlgoComputeWorldBounds.WorldBounds->Value));
//	}
//	void Execute(Ni::NodeCount count)const
//	{
//		for (auto i = 0; i < count; ++i)
//		{
//			Execute(Ni::NodeIndex(i));
//		}
//	}
//};
//
//
//
//
//
//
//
//IMPLEMENT_SIMPLE_AUTOMATION_TEST(TestNiCascade, "NiCascade", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
//bool TestNiCascade::RunTest(const FString& Parameters)
//{
//	Ni::ComponentType typeCoLocalTransform((CoLocalTransform*)nullptr);
//	Ni::ComponentType typeCoWorldTransform((CoWorldTransform*)nullptr);
//
//	Ni::ComponentType typeCoVertexPosition((CoVertexPosition*)nullptr);
//
//	Ni::ComponentType typeCoWorldBounds((CoWorldBounds*)nullptr);
//	Ni::ComponentType typeCoChunkWorldBounds((CoChunkWorldBounds*)nullptr);
//
//	Ni::ComponentType typeCoLocalBounds((CoLocalBounds*)nullptr);
//	Ni::ComponentType typeCoChunkLocalBounds((CoChunkLocalBounds*)nullptr);
//
//	Ni::ComponentType typeCoConvexHull((CoConvexHull*)nullptr);
//	Ni::ComponentType typeCoChunkConvexHull((CoChunkConvexHull*)nullptr);
//
//	Ni::ComponentType typeCoParentInChunk((Ni::CoParentInChunk*)nullptr);
//
//	Ni::ChunkStructure aConvexHull(typeCoVertexPosition, typeCoChunkLocalBounds);
//	Ni::ChunkStructure aRigidBodiesVarious(typeCoWorldTransform, typeCoWorldBounds, typeCoConvexHull);
//	Ni::ChunkStructure aRigidBodiesInstanced(typeCoWorldTransform, typeCoWorldBounds, typeCoChunkConvexHull);
//	Ni::ChunkStructure aSkinnedBody(typeCoParentInChunk, typeCoLocalTransform, typeCoWorldTransform, typeCoChunkWorldBounds);
//
//	//FBox2f
//	return true;
//}