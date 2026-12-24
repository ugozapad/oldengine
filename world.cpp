#include <string.h>
#include "debug.h"
#include "world.h"
#include "object.h"
#include "renderer.h"
#include "timer.h"
#include "player.h"

CWorld::CWorld()
{
}

CWorld::~CWorld()
{
	objects.RemoveAll();
}

void CWorld::LoadWorld(const char* filename)
{
	bool isText = !!strstr(filename, ".txt");
	
	FILE* file = fopen(filename, isText ? "r" : "rb");
	if (!file)
	{
		DPrintf("CWorld::LoadWorld: World '%s' is not found\n", filename);
		return;
	}
	
	if (isText)
	{
		LoadTextWorld(file);
	}
	
	fclose(file);
}

void RemoveNextLine(char *buffer, size_t size)
{
	for (size_t i = 0; i < size; i++)
	{
		if (buffer[i] == '\n')
			buffer[i] = '\0';
	}
}

void CWorld::LoadTextWorld(FILE* file)
{
	ASSERT(file);
	
	bool beginObject = false;
	bool endObject = false;
	static char entitynameBuffer[256];
	static char classnameBuffer[256];
	static char visualnameBuffer[256];
	static char tagnameBuffer[256];
	
	Vec3 pos; memset(&pos, 0, sizeof(pos));
	Vec3 rot; memset(&rot, 0, sizeof(rot));
	entitynameBuffer[0] = '\0';
	classnameBuffer[0] = '\0';
	visualnameBuffer[0] = '\0';
	tagnameBuffer[0] = '\0';
	
	while (true)
	{
		if (endObject) {
			CObject* object = objfactory.CreateByName(classnameBuffer);
			object->position = pos;
			object->rotation = rot;
			object->LoadVisual(visualnameBuffer);
			InsertObject(object);
			
			endObject = false;

			memset(entitynameBuffer, 0, sizeof(entitynameBuffer));
			entitynameBuffer[0] = '\0';
			memset(classnameBuffer, 0, sizeof(classnameBuffer));
			classnameBuffer[0] = '\0';
			memset(visualnameBuffer, 0, sizeof(visualnameBuffer));
			visualnameBuffer[0] = '\0';
			memset(tagnameBuffer, 0, sizeof(tagnameBuffer));
			tagnameBuffer[0] = '\0';
		}

		char lineHeader[128];

		// read the first word of the line
		int res = fscanf(file, "%s", lineHeader);
		if (res == EOF)
			break; // EOF = End Of File. Quit the loop.
		
		if (lineHeader[0] == '#')
		{
			// Probably a comment, eat up the rest of the line
			static char stupidBuffer[1000];
			fgets(stupidBuffer, 1000, file);
			continue;
		}

		if (!beginObject)
		{
			if (strcmp(lineHeader, "BeginObject") == 0)
			{
				fscanf(file, "%s", entitynameBuffer);
				//fgets(entitynameBuffer, sizeof(entitynameBuffer), file);
				RemoveNextLine(entitynameBuffer, sizeof(entitynameBuffer));
				beginObject = true;
			}
		}
		else
		{
			if (strcmp(lineHeader, "ClassName") == 0) {
				fscanf(file, "%s", classnameBuffer);
				//fgets(classnameBuffer, sizeof(classnameBuffer), file);
				RemoveNextLine(classnameBuffer, sizeof(classnameBuffer));
			} else if (strcmp(lineHeader, "Visual") == 0) {
				fscanf(file, "%s", visualnameBuffer);
				//fgets(visualnameBuffer, sizeof(visualnameBuffer), file);
				RemoveNextLine(visualnameBuffer, sizeof(visualnameBuffer));
			} else if (strcmp(lineHeader, "Position") == 0) {
				fscanf(file, "%f %f %f\n", &pos.x, &pos.y, &pos.z);
			} else if (strcmp(lineHeader, "Rotation") == 0) {
				fscanf(file, "%f %f %f\n", &rot.x, &rot.y, &rot.z);
			} else if (strcmp(lineHeader, "EndObject") == 0) {
				beginObject = false;
				endObject = true;
			} /*else if (strcmp(lineHeader, "Tag") == 0) {
				fscanf(file, "%s", tagnameBuffer);
				RemoveNextLine(tagnameBuffer);
			} */
		}
	}

	fclose(file);
}

void CWorld::Update()
{
	int numObjects = objects.GetSize();
	for (int i = 0; i < numObjects; i++)
	{
		CObject* object = objects[i];
		if (object)
			object->Update();
	}
}

void CWorld::Render()
{
	int numObjects = objects.GetSize();
	for (int i = 0; i < numObjects; i++)
	{
		if (objects[i])
		{
			objects[i]->Render();
		}
	}
}

void CWorld::InsertObject(CObject* object)
{
	// if object already exist
	if ( objects.Contains(object) )
	{
		ASSERT(object && "Trying to add already existed object");
		return;
	}

	objects.Add( object ); 
}

void CWorld::RemoveObject(CObject* object)
{
	ASSERT( object );

	// if object already added
	if ( !objects.Contains( object ) )
	{
		ASSERT( object && "Trying to remove unknowed object" );
		return;
	}
	
	int idx = objects.IndexOf(object);
	objects.RemoveAt(idx);
}

CLevelController* levelcontroller = NULL;

CLevelController::CLevelController()
{
	m_score = 0;
}

CLevelController::~CLevelController()
{
}

/***********************************************/

class CQuadTreeNode
{
public:
	TArray<CObject*> objects;

	Vec3 boxmin;
	Vec3 boxmax;

public:

};

/***********************************************/

class CQuadTree
{
public:
	TArray<CQuadTreeNode*> nodes;
	CQuadTreeNode* rootnode;

public:
	CQuadTree();
	~CQuadTree();

private:
	CQuadTreeNode* AllocNode();
};

CQuadTree::CQuadTree()
{
	rootnode=NULL;
}

CQuadTree::~CQuadTree()
{
}

CQuadTreeNode* CQuadTree::AllocNode()
{
	CQuadTreeNode* node = new CQuadTreeNode();
	nodes.Add(node);
	return node;
}

/***********************************************/

class CCForm_Base
{
public:

};

class CCForm_Description
{
public:
	CCForm_Description( CCForm_Base* (*createFunc)() );
	~CCForm_Description();

private:
	 CCForm_Base* (*m_createFunc)();
	 int m_Id;
};

TArray<CCForm_Description*>* g_CForm_Descriptions = NULL;

CCForm_Description::CCForm_Description( CCForm_Base* (*createFunc)() )
{
	if( !g_CForm_Descriptions )
		g_CForm_Descriptions = new TArray<CCForm_Description*>();

	ASSERT( createFunc );
	m_createFunc = createFunc;


	ASSERT( g_CForm_Descriptions );

	m_Id = g_CForm_Descriptions->GetSize();
	g_CForm_Descriptions->Add(this);
}

CCForm_Description::~CCForm_Description()
{
	// if description already added
	ASSERT ( g_CForm_Descriptions->Contains( this ) );

	int idx = g_CForm_Descriptions->IndexOf( this );
	g_CForm_Descriptions->RemoveAt( idx );

	if( g_CForm_Descriptions->GetSize()==0 )
	{
		delete g_CForm_Descriptions;
		g_CForm_Descriptions=NULL;
	}
}

class CCForm_Sphere : public CCForm_Base
{
private:
	static CCForm_Description s_descriptor;
};

CCForm_Base* CreateCFormSphere()
{
	return new CCForm_Sphere();
}

CCForm_Description CCForm_Sphere::s_descriptor( CreateCFormSphere );

class CRigidBody
{
private:
	Vec3 Pos;
	Matrix3x3 Orient;

	Vec3 Velocity;
	Vec3 AngularMomentum;

	Vec3 CMForce;
	Vec3 Torque;

	// auxiliary quantities
	Matrix3x3 InverseWorldInertiaTensor;
	Vec3 AngularVelocity;

	float Mass;
	float MassInv;

	float OneOverMass;
	Matrix3x3 InverseBodyInertiaTensor;
	float CoefficientOfRestitution;

public:
	CRigidBody();
	~CRigidBody();

	void Integrate(float dt);
};

CRigidBody::CRigidBody()
{
}

CRigidBody::~CRigidBody()
{
}

void CRigidBody::Integrate(float dt)
{
	// integrate primary quantities

	Pos += Velocity * dt;
	Orient = Orient + dt * Matrix3x3(AngularVelocity) * Orient;
	OrthonormalizeOrientation(Orient);

	Velocity += (dt * OneOverMass) * CMForce;
	AngularMomentum += dt * Torque;

	// compute auxiliary quantities

	InverseWorldInertiaTensor = Orient *
		InverseBodyInertiaTensor *
		Transpose(Orient);
	
	AngularVelocity = InverseWorldInertiaTensor *
		AngularMomentum;
}

void IntegrateBodies( TArray<CRigidBody*>& bodies, float dt )
{
	for( int i = 0; i < bodies.GetSize(); i++ )
	{
		ASSERT(bodies[i]);
		bodies[i]->Integrate(dt);
	}
}

/*----------------------------------------------------------------------------

Declarations for physics code.

*/

float const Epsilon = float(0.00001);
int GravityActive = 1;
Vec3 Gravity = Vec3( float(0), float(0), float(-10) ) ;

int DampingActive = 0;
float const NoKdl = float(0.002);        // the no-damping linear damping factor
float const NoKda = float(0.001);       // the no-damping angular damping factor
float const Kdl = float(0.04);           // linear damping factor
float const Kda = float(0.01);           // angular damping factor

struct rigid_body
{
    float OneOverMass;
	Matrix3x3 InverseBodyInertiaTensor;
    float CoefficientOfRestitution;

    int unsigned NumberOfBoundingVertices;
    enum { MaxNumberOfBoundingVertices = 20 };
    Vec3 aBodyBoundingVertices[MaxNumberOfBoundingVertices];

    enum { NumberOfConfigurations = 2 };

    struct configuration
    {
        // primary quantities
        Vec3 CMPosition;
		Matrix3x3 Orientation;

        Vec3 CMVelocity;
        Vec3 AngularMomentum;

        Vec3 CMForce;
        Vec3 Torque;

        // auxiliary quantities
		Matrix3x3 InverseWorldInertiaTensor;
        Vec3 AngularVelocity;
        
        Vec3 aBoundingVertices[MaxNumberOfBoundingVertices];

    } aConfigurations[NumberOfConfigurations];
};

class simulation_world
{
public:

    simulation_world( float WorldX, float WorldY, float WorldZ );

    void Simulate( float DeltaTime );
    void Render( void );
    
    ~simulation_world( void );

private:

    void InitializeBodies( void );
    void InitializeRendering( void );

    enum collision_state
    {
        Penetrating,
        Colliding,
        Clear
    } CollisionState;

    Vec3 CollisionNormal;
    int CollidingBodyIndex;
    int CollidingCornerIndex;

    int SourceConfigurationIndex;
    int TargetConfigurationIndex;

    void ComputeForces( int ConfigurationIndex );
    void Integrate( float DeltaTime );
    collision_state CheckForCollisions( int ConfigurationIndex );
    void ResolveCollisions( int ConfigurationIndex );
    void CalculateVertices( int ConfigurationIndex );

    enum { NumberOfWalls = 6 };
    struct wall
    {
        // define wall by plane equation
        Vec3 Normal;        // inward pointing
        float d;                 // ax + by + cz + d = 0
    } aWalls[NumberOfWalls];

    enum { NumberOfBodies = 6 };
    rigid_body aBodies[NumberOfBodies];
};

/*----------------------------------------------------------------------------

Simulate - Integrate forward DeltaTime seconds.

@todo do I need to store the last simulation time?

*/

void simulation_world::Simulate( float DeltaTime )
{
    float CurrentTime = float(0);
    float TargetTime = DeltaTime;

    while(CurrentTime < DeltaTime)
    {
        ComputeForces(SourceConfigurationIndex);

        Integrate(TargetTime-CurrentTime);

        CalculateVertices(TargetConfigurationIndex);

        CheckForCollisions(TargetConfigurationIndex);

        if(CollisionState == Penetrating)
        {
            // we simulated too far, so subdivide time and try again
            TargetTime = (CurrentTime + TargetTime) / float(2);

            // blow up if we aren't moving forward each step, which is
            // probably caused by interpenetration at the frame start

            ASSERT(fabs(TargetTime - CurrentTime) > Epsilon);
        }
        else
        {
            // either colliding or clear

            if(CollisionState == Colliding)
            {
                // @todo handle multiple simultaneous collisions

                int Counter = 0;
                do
                {
                    ResolveCollisions(TargetConfigurationIndex);
                    Counter++;
                } while((CheckForCollisions(TargetConfigurationIndex) ==
                            Colliding) && (Counter < 100));

                ASSERT(Counter < 100);
            }

            // we made a successful step, so swap configurations
            // to "save" the data for the next step
            
            CurrentTime = TargetTime;
            TargetTime = DeltaTime;

            SourceConfigurationIndex = SourceConfigurationIndex ? 0 : 1;
            TargetConfigurationIndex = TargetConfigurationIndex ? 0 : 1;
        }
    }
}

/*----------------------------------------------------------------------------

ComputeForces - compute forces for gravity, spring, etc.

*/

void simulation_world::ComputeForces( int ConfigurationIndex )
{
    int Counter;

    for(Counter = 0;Counter < NumberOfBodies;Counter++)
    {
        rigid_body &Body = aBodies[Counter];
        rigid_body::configuration &Configuration =
            Body.aConfigurations[ConfigurationIndex];

        // clear forces

        Configuration.Torque = Vec3();
        Configuration.CMForce = Vec3();

        if(GravityActive)
        {
            Configuration.CMForce += Gravity / Body.OneOverMass; 
        }

        if(DampingActive)
        {
            Configuration.CMForce += -Kdl * Configuration.CMVelocity;
            Configuration.Torque += -Kda * Configuration.AngularVelocity;
        }
        else
        {
            // there's always a little damping because our integrator sucks
            Configuration.CMForce += -NoKdl * Configuration.CMVelocity;
            Configuration.Torque += -NoKda * Configuration.AngularVelocity;
        }
    }

    //if(BodySpringsActive)
    //{
    //    for(int i = 0;i < NumberOfBodySprings;i++)
    //    {
    //        body_spring &SpringStructure = aBodySprings[i];

    //        rigid_body &Body0 = aBodies[SpringStructure.Body0Index];
    //        rigid_body::configuration &Configuration0 =
    //            Body0.aConfigurations[ConfigurationIndex];
    //        Vec3 Position0 =
    //            Configuration0.aBoundingVertices[
    //                SpringStructure.Body0VertexIndex];
    //        Vec3 U0 = Position0 - Configuration0.CMPosition;
    //        Vec3 VU0 = Configuration0.CMVelocity +
    //            CrossProduct(Configuration0.AngularVelocity,U0);
    //
    //        rigid_body &Body1 = aBodies[SpringStructure.Body1Index];
    //        rigid_body::configuration &Configuration1 =
    //            Body1.aConfigurations[ConfigurationIndex];
    //        Vec3 Position1 =
    //            Configuration1.aBoundingVertices[
    //                SpringStructure.Body1VertexIndex];
    //        Vec3 U1 = Position1 - Configuration1.CMPosition;
    //        Vec3 VU1 = Configuration1.CMVelocity +
    //            CrossProduct(Configuration1.AngularVelocity,U1);
    //
    //        // spring goes from 0 to 1
    //
    //        Vec3 SpringVector = Position1 - Position0;
    //        Vec3 Spring = -Kbs * SpringVector;
    //
    //        Vec3 RelativeVelocity = VU1 - VU0;
    //        // project velocity onto spring to get damping vector
    //        // this is basically a Gram-Schmidt projection
    //        Vec3 DampingForce =
    //            -Kbd * (DotProduct(RelativeVelocity,SpringVector)/
    //                    DotProduct(SpringVector,SpringVector)) * SpringVector;
    //
    //        Spring += DampingForce;
    //
    //        Configuration0.CMForce -= Spring;
    //        Configuration0.Torque -= CrossProduct(U0,Spring);
    //
    //        Configuration1.CMForce += Spring;
    //        Configuration1.Torque += CrossProduct(U1,Spring);
    //    }
    //}

    //if(WorldSpringsActive)
    //{
    //    for(int i = 0;i < NumberOfWorldSprings;i++)
    //    {
    //        world_spring &SpringStructure = aWorldSprings[i];
    //        
    //        rigid_body &Body = aBodies[SpringStructure.BodyIndex];
    //        rigid_body::configuration &Configuration =
    //            Body.aConfigurations[ConfigurationIndex];
    //        
    //        Vec3 Position = Configuration.aBoundingVertices[
    //            SpringStructure.VertexIndex];
    //        Vec3 U = Position - Configuration.CMPosition;
    //        Vec3 VU = Configuration.CMVelocity +
    //            CrossProduct(Configuration.AngularVelocity,U);
    //        
    //        Vec3 Spring = -Kws * (Position - SpringStructure.Anchor);
    //        // project velocity onto spring to get damping vector
    //        // this is basically a Gram-Schmidt projection
    //        Vec3 DampingForce =
    //            -Kwd*(DotProduct(VU,Spring)/DotProduct(Spring,Spring)) * Spring;
    //        
    //        Spring += DampingForce;
    //        
    //        Configuration.CMForce += Spring;
    //        Configuration.Torque += CrossProduct(U,Spring);
    //    }
    //}
}   


/*----------------------------------------------------------------------------

CalculateVertices - figure out the body vertices from the configuration

@todo should't this be in the body?

*/

void simulation_world::CalculateVertices( int ConfigurationIndex )
{
    for(int Counter = 0;Counter < NumberOfBodies;Counter++)
    {
        rigid_body &Body = aBodies[Counter];
        rigid_body::configuration &Configuration =
                Body.aConfigurations[ConfigurationIndex];
            
        Matrix3x3 const &A = Configuration.Orientation;
        Vec3 const &R = Configuration.CMPosition;

        ASSERT(Body.NumberOfBoundingVertices <
               Body.MaxNumberOfBoundingVertices);
        for(int unsigned i = 0;i < Body.NumberOfBoundingVertices;i++)
        {
            Configuration.aBoundingVertices[i] =
                R + A * Body.aBodyBoundingVertices[i];
        }
    }
}

/*----------------------------------------------------------------------------

Integrate - integrate the rigid body configurations forward in time from
                source config to target config

@todo calculate initial derivatives _once_
@todo use something better than Euler's method

*/

void simulation_world::Integrate( float DeltaTime )
{
    int Counter;

    for(Counter = 0;Counter < NumberOfBodies;Counter++)
    {
        rigid_body::configuration &Source =
            aBodies[Counter].aConfigurations[SourceConfigurationIndex];
        rigid_body::configuration &Target =
            aBodies[Counter].aConfigurations[TargetConfigurationIndex];

        // integrate primary quantities

        Target.CMPosition = Source.CMPosition +
                DeltaTime * Source.CMVelocity;

        Target.Orientation = Source.Orientation +
                DeltaTime *
                Matrix3x3(Source.AngularVelocity) *
                Source.Orientation;

        Target.CMVelocity = Source.CMVelocity +
                (DeltaTime * aBodies[Counter].OneOverMass) * Source.CMForce;

        Target.AngularMomentum = Source.AngularMomentum +
                DeltaTime * Source.Torque;

        OrthonormalizeOrientation(Target.Orientation);

        // compute auxiliary quantities

        Target.InverseWorldInertiaTensor = Target.Orientation *
                aBodies[Counter].InverseBodyInertiaTensor *
                Transpose(Target.Orientation);

        Target.AngularVelocity = Target.InverseWorldInertiaTensor *
                Target.AngularMomentum;
    }
}


/*----------------------------------------------------------------------------

CheckForCollisions - test the current configuration for collisions

@todo handle multiple simultaneous collisions

*/

simulation_world::collision_state
simulation_world::CheckForCollisions( int ConfigurationIndex )
{
    // be optimistic!
    CollisionState = Clear;
    float const DepthEpsilon = 0.001f;

    for(int BodyIndex = 0;(BodyIndex < NumberOfBodies) &&
            (CollisionState != Penetrating);BodyIndex++)
    {
        rigid_body &Body = aBodies[BodyIndex];
        rigid_body::configuration &Configuration =
                Body.aConfigurations[ConfigurationIndex];

        for(int unsigned Counter = 0;
            (Counter < Body.NumberOfBoundingVertices) &&
                (CollisionState != Penetrating);Counter++)
        {
            Vec3 Position = Configuration.aBoundingVertices[Counter];
            Vec3 U = Position - Configuration.CMPosition;

            Vec3 Velocity = Configuration.CMVelocity +
                        CrossProduct(Configuration.AngularVelocity,U);

            for(int WallIndex = 0;(WallIndex < NumberOfWalls) &&
                (CollisionState != Penetrating);WallIndex++)
            {
                wall &Wall = aWalls[WallIndex];

                float axbyczd = DotProduct(Position,Wall.Normal) + Wall.d;

                if(axbyczd < -DepthEpsilon)
                {
                    CollisionState = Penetrating;
                }
                else
                if(axbyczd < DepthEpsilon)
                {
                    float RelativeVelocity = DotProduct(Wall.Normal,Velocity);

                    if(RelativeVelocity < float(0))
                    {
                        CollisionState = Colliding;
                        CollisionNormal = Wall.Normal;
                        CollidingCornerIndex = Counter;
                        CollidingBodyIndex = BodyIndex;
                    }
                }
            }
        }
    }

    return CollisionState;
}


/*----------------------------------------------------------------------------

ResolveCollisions - calculate collision impulses

@todo handle multiple simultaneous collisions

*/

void simulation_world::ResolveCollisions( int ConfigurationIndex )
{
    rigid_body &Body = aBodies[CollidingBodyIndex];
    rigid_body::configuration &Configuration =
        Body.aConfigurations[ConfigurationIndex];
    
    Vec3 Position =
        Configuration.aBoundingVertices[CollidingCornerIndex];
    
    Vec3 R = Position - Configuration.CMPosition;

    Vec3 Velocity = Configuration.CMVelocity +
        CrossProduct(Configuration.AngularVelocity,R);
    
    float ImpulseNumerator = -(float(1) + Body.CoefficientOfRestitution) *
        DotProduct(Velocity,CollisionNormal);

    float ImpulseDenominator = Body.OneOverMass +
        DotProduct(CrossProduct(Configuration.InverseWorldInertiaTensor *
                                CrossProduct(R,CollisionNormal),R),
                   CollisionNormal);
    
    Vec3 Impulse = (ImpulseNumerator/ImpulseDenominator) * CollisionNormal;
    
    // apply impulse to primary quantities
    Configuration.CMVelocity += Body.OneOverMass * Impulse;
    Configuration.AngularMomentum += CrossProduct(R,Impulse);
    
    // compute affected auxiliary quantities
    Configuration.AngularVelocity = Configuration.InverseWorldInertiaTensor *
        Configuration.AngularMomentum;
}

