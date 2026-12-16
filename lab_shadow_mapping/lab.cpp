// Include C++ headers
#include <iostream>
#include <string>

// Include GLEW
#include <GL/glew.h>

// Include GLFW
#include <glfw3.h>

// Include GLM
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

// Shader loading utilities and other
#include <common/shader.h>
#include <common/util.h>
#include <common/camera.h>
#include <common/model.h>
#include <common/texture.h>
#include <common/light.h> 
#include <obj_classes/plane.h>
#include <obj_classes/base.h>
#include <obj_classes/tanks.h>
#include <obj_classes/guns.h>
#include <obj_classes/mountain.h>
#include <obj_classes/bullets.h>
#include <obj_classes/billboards.h>

using namespace std;
using namespace glm;

// Function prototypes
void initialize();
void createContext();
void mainLoop();
void free();

#define W_WIDTH 1024
#define W_HEIGHT 768
#define TITLE "Shadow Mapping"

#define SHADOW_WIDTH 1024
#define SHADOW_HEIGHT 1024

// Creating a structure to store the material parameters of an object
struct Material {
	vec4 Ka;
	vec4 Kd;
	vec4 Ks;
	float Ns;
};


// Global Variables
GLFWwindow* window;
Camera* camera;
Light* light[2];
GLuint shaderProgram, depthProgram, miniMapProgram;
Drawable* model1;
Drawable* model2;
//Drawable* model_light_1;
//Drawable* model_light_2;
Drawable* plane;
GLuint modelDiffuseTexture, modelSpecularTexture;
//GLuint depthFrameBuffer, depthTexture;
GLuint depthFrameBuffer[2], depthTexture[2];

Drawable* quad;

// locations for shaderProgram
GLuint viewMatrixLocation;
GLuint projectionMatrixLocation;
GLuint modelMatrixLocation;
GLuint KaLocation, KdLocation, KsLocation, NsLocation;
GLuint LaLocation_1, LdLocation_1, LsLocation_1;
GLuint lightPositionLocation_1;
GLuint lightPowerLocation_1;
GLuint LaLocation_2, LdLocation_2, LsLocation_2;
GLuint lightPositionLocation_2;
GLuint lightPowerLocation_2;
GLuint diffuseColorSampler;
GLuint specularColorSampler;
GLuint useTextureLocation;
GLuint depthMapSampler_1, depthMapSampler_2;
GLuint lightVPLocation_1, lightVPLocation_2;
GLuint lightDirectionLocation;
GLuint lightFarPlaneLocation;
GLuint lightNearPlaneLocation;

// shere lights
vector<vec3> model_light_1_vertices, model_light_1_normals;
vector<vec2> model_light_1_UVs;
vector<vec3> model_light_2_vertices, model_light_2_normals;
vector<vec2> model_light_2_UVs;

GLuint objVAO, objVerticiesVBO, objNormalsVBO, objUVVBO;

// locations for depthProgram
GLuint shadowViewProjectionLocation;
GLuint shadowModelLocation;

// locations for miniMapProgram
GLuint quadTextureSamplerLocation;

// Drawables
MyOBJDraw* myObjs[7];

// NOTE: Since the Light and Material struct are used in the shader programs as well 
//		 it is recommended to create a function that will update all the parameters 
//       of an object.
// 
// Creating a function to upload (make uniform) the light parameters to the shader program

void create_frameBuffer_and_depth_texture(int i) {

	glGenFramebuffers(i + 1, &depthFrameBuffer[i]);
	// Binding the framebuffer, all changes bellow will affect the binded framebuffer
	// **Don't forget to bind the default framebuffer at the end of initialization
	glBindFramebuffer(GL_FRAMEBUFFER, depthFrameBuffer[i]);


	// We need a texture to store the depth image
	glGenTextures(1, &depthTexture[i]);
	glBindTexture(GL_TEXTURE_2D, depthTexture[i]);
	// Telling opengl the required information about the texture
	glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, SHADOW_WIDTH, SHADOW_HEIGHT, 0,
		GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);							// Task 4.5 Texture wrapping methods
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthTexture[i], 0);

	// Since the depth buffer is only for the generation of the depth texture, 
	// there is no need to have a color output
	glDrawBuffer(GL_NONE);
	glReadBuffer(GL_NONE);


	// Finally, we have to always check that our frame buffer is ok
	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
		glfwTerminate();
		throw runtime_error("Frame buffer not initialized correctly");
	}

	// Binding the default framebuffer
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void createContext() {

	// Create and complile our GLSL program from the shader
	const char* test = "ShadowMapping.fragmentshader";
	shaderProgram = loadShaders("ShadowMapping.vertexshader", test);

	// Task 3.1 
	// Create and load the shader program for the depth buffer construction
	// You need to load and use the Depth.vertexshader, Depth.fragmentshader
	// NOTE: These files are not visible in the visual studio, as they are not a part of
	//       the main project. To add a new file to our project, we need to add it to the
	//       CMAKELists.txt and build the project again. 
	// NOTE: We alse need to create a global variable to store new shader program
	depthProgram = loadShaders("ShadowMapping.vertexshader", "Depth.fragmentshader");


	// Task 2.1
	// Use the SimpleTexture.vertexshader, "SimpleTexture.fragmentshader"
	miniMapProgram = loadShaders("SimpleTexture.vertexshader", "SimpleTexture.fragmentshader");


	// NOTE: Don't forget to delete the shader programs on the free() function


	// Get pointers to uniforms
	// --- shaderProgram ---
	projectionMatrixLocation = glGetUniformLocation(shaderProgram, "P");
	viewMatrixLocation = glGetUniformLocation(shaderProgram, "V");
	modelMatrixLocation = glGetUniformLocation(shaderProgram, "M");
	// for phong lighting
	KaLocation = glGetUniformLocation(shaderProgram, "mtl.Ka");
	KdLocation = glGetUniformLocation(shaderProgram, "mtl.Kd");
	KsLocation = glGetUniformLocation(shaderProgram, "mtl.Ks");
	NsLocation = glGetUniformLocation(shaderProgram, "mtl.Ns");

	// light 1
	LaLocation_1 = glGetUniformLocation(shaderProgram, "light1.La");
	LdLocation_1 = glGetUniformLocation(shaderProgram, "light1.Ld");
	LsLocation_1 = glGetUniformLocation(shaderProgram, "light1.Ls");
	lightPositionLocation_1 = glGetUniformLocation(shaderProgram, "light1.lightPosition_worldspace");
	lightPowerLocation_1 = glGetUniformLocation(shaderProgram, "light1.power");

	// light 2
	LaLocation_2 = glGetUniformLocation(shaderProgram, "light2.La");
	LdLocation_2 = glGetUniformLocation(shaderProgram, "light2.Ld");
	LsLocation_2 = glGetUniformLocation(shaderProgram, "light2.Ls");
	lightPositionLocation_2 = glGetUniformLocation(shaderProgram, "light2.lightPosition_worldspace");
	lightPowerLocation_2 = glGetUniformLocation(shaderProgram, "light2.power");

	diffuseColorSampler = glGetUniformLocation(shaderProgram, "diffuseColorSampler");
	specularColorSampler = glGetUniformLocation(shaderProgram, "specularColorSampler");

	// Task 1.4
	useTextureLocation = glGetUniformLocation(shaderProgram, "useTexture");

	// locations for shadow rendering
	depthMapSampler_1 = glGetUniformLocation(shaderProgram, "shadowMapSampler_1");
	depthMapSampler_2 = glGetUniformLocation(shaderProgram, "shadowMapSampler_2");
	lightVPLocation_1 = glGetUniformLocation(shaderProgram, "lightVP_1");
	lightVPLocation_2 = glGetUniformLocation(shaderProgram, "lightVP_2");


	// --- depthProgram ---
	shadowViewProjectionLocation = glGetUniformLocation(depthProgram, "VP");
	shadowModelLocation = glGetUniformLocation(depthProgram, "M");

	// create objects
	myObjs[0] = new Plane();
	myObjs[1] = new Tanks();
	myObjs[2] = new Mountain();
	myObjs[3] = new Guns();
	myObjs[4] = new Base();	
	myObjs[5] = new Bullets();
	myObjs[6] = new Billboards();
	

	create_frameBuffer_and_depth_texture(0);
	//create_frameBuffer_and_depth_texture(1);
}

void free() {
	// Delete Shader Programs
	glDeleteProgram(shaderProgram);
	glDeleteProgram(depthProgram);
	glDeleteProgram(miniMapProgram);

	glfwTerminate();

	for (int i = 0; i < sizeof(myObjs) / sizeof(myObjs[0]); i++)
	{
		myObjs[i]->free_obj();
	}
}


void depth_pass(mat4 viewMatrix, mat4 projectionMatrix, int i) {

	// Task 3.3
	//*/


	// Setting viewport to shadow map size
	glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);


	// Binding the depth framebuffer
	glBindFramebuffer(GL_FRAMEBUFFER, depthFrameBuffer[i]);

	// Cleaning the framebuffer depth information (stored from the last render)
	glClear(GL_DEPTH_BUFFER_BIT);

	// Selecting the new shader program that will output the depth component
	glUseProgram(depthProgram);

	// sending the view and projection matrix to the shader
	mat4 view_projection = projectionMatrix * viewMatrix;
	glUniformMatrix4fv(shadowViewProjectionLocation, 1, GL_FALSE, &view_projection[0][0]);


	// ---- rendering the scene ---- //
	// creating suzanne model matrix and sending to GPU
	light[0]->uploadLight(LaLocation_1, LdLocation_1, LsLocation_1, lightPositionLocation_1, lightPowerLocation_1);

	for (int i = 0; i < sizeof(myObjs) / sizeof(myObjs[0])-1; i++)
	{
		int select = 0;

		if (i == 2)
			select = 40;

		myObjs[i]->draw_obj(projectionMatrix, viewMatrix, depthProgram, select, true);
	}

	// binding the default framebuffer again
	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	//*/
}

void bind_and_draw(vector<vec3> objVertices, vector<vec2> objUVs, vector<vec3> objNormals) {

	glGenVertexArrays(1, &objVAO);
	glBindVertexArray(objVAO);

	// vertex VBO
	glGenBuffers(1, &objVerticiesVBO);
	glBindBuffer(GL_ARRAY_BUFFER, objVerticiesVBO);
	glBufferData(GL_ARRAY_BUFFER, objVertices.size() * sizeof(glm::vec3),
		&objVertices[0], GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(0);

	// Homework 1: were the model normals not given, how would you compute them?
	glGenBuffers(1, &objNormalsVBO);
	glBindBuffer(GL_ARRAY_BUFFER, objNormalsVBO);
	glBufferData(GL_ARRAY_BUFFER, objNormals.size() * sizeof(glm::vec3),
		&objNormals[0], GL_STATIC_DRAW);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(1);

	// uvs VBO
	glGenBuffers(1, &objUVVBO);
	glBindBuffer(GL_ARRAY_BUFFER, objUVVBO);
	glBufferData(GL_ARRAY_BUFFER, objUVs.size() * sizeof(glm::vec2),
		&objUVs[0], GL_STATIC_DRAW);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(2);

	glDrawArrays(GL_TRIANGLES, 0, objVertices.size());

	glDeleteBuffers(1, &objVerticiesVBO);
	glDeleteBuffers(1, &objNormalsVBO);
	glDeleteBuffers(1, &objUVVBO);
	glDeleteVertexArrays(1, &objVAO);
}

void lighting_pass(mat4 viewMatrix, mat4 projectionMatrix) {

	// Step 1: Binding a frame buffer
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glViewport(0, 0, W_WIDTH, W_HEIGHT);

	// Step 2: Clearing color and depth info
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// Step 3: Selecting shader program
	glUseProgram(shaderProgram);

	// Making view and projection matrices uniform to the shader program
	glUniformMatrix4fv(viewMatrixLocation, 1, GL_FALSE, &viewMatrix[0][0]);
	glUniformMatrix4fv(projectionMatrixLocation, 1, GL_FALSE, &projectionMatrix[0][0]);

	// uploading the light parameters to the shader program
	//LaLocation, GLuint LdLocation, GLuint LsLocation, GLuint lightPositionLocation, GLuint lightPowerLocation
	light[0]->uploadLight(LaLocation_1, LdLocation_1, LsLocation_1, lightPositionLocation_1, lightPowerLocation_1);
	//light[1]->uploadLight(LaLocation_2, LdLocation_2, LsLocation_2, lightPositionLocation_2, lightPowerLocation_2);

	// Task 4.1 Display shadows on the scene
	//*/
	// Sending the shadow texture to the shaderProgram
	glActiveTexture(GL_TEXTURE5);								// Activate texture position
	glBindTexture(GL_TEXTURE_2D, depthTexture[0]);			// Assign texture to position 
	glUniform1i(depthMapSampler_1, 5);

	//glActiveTexture(GL_TEXTURE4);								// Activate texture position
	//glBindTexture(GL_TEXTURE_2D, depthTexture[1]);			// Assign texture to position 
	//glUniform1i(depthMapSampler_2, 4);

	// Sending the light View-Projection matrix to the shader program
	mat4 light_VP = light[0]->lightVP();
	glUniformMatrix4fv(lightVPLocation_1, 1, GL_FALSE, &light_VP[0][0]);
	light_VP = light[1]->lightVP();
	glUniformMatrix4fv(lightVPLocation_2, 1, GL_FALSE, &light_VP[0][0]);
	//*/




	// ----------------------------------------------------------------- //
	// --------------------- Drawing scene objects --------------------- //	
	// ----------------------------------------------------------------- //

	// Task 1.2 - Draw the sphere on the scene
	// Use a scaling of 0.5 across all dimensions and translate it to (-3, 1, -3)
	
	Light& light1 = *light[0];
	vec3 trans = light1.lightPosition_worldspace;
	mat4 modelMatrix2 = translate(mat4(1.0f), trans);
	glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &modelMatrix2[0][0]);
	//uploadMaterial(polishedSilver);
	glUniform1i(useTextureLocation, 0);
	//model_light_1->bind();
	//model_light_1->draw();

	//bind_and_draw(model_light_1_vertices, model_light_1_UVs, model_light_1_normals);

	for (int i = 0; i < sizeof(myObjs) / sizeof(myObjs[0]); i++)
	{
		int select = 0;

		if (i == 2)
			select = 40;

		myObjs[i]->draw_obj(projectionMatrix, viewMatrix, shaderProgram, select, false);
	}
}

// Task 2.3: visualize the depth_map on a sub-window at the top of the screen
void renderDepthMap() {
	// using the correct shaders to visualize the depth texture on the quad
	glUseProgram(miniMapProgram);

	//enabling the texture - follow the aforementioned pipeline
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, depthTexture[0]);
	glUniform1i(quadTextureSamplerLocation, 0);

	// Drawing the quad
	quad->bind();
	quad->draw();
}



void mainLoop() {


	light[0]->update();
	//light[1]->update();

	// Task 3.3
	// Create the depth buffer

	int select_light = 0;

	do {

		if ((glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)) {
			select_light = 0;
		}
		else if ((glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)) {
			select_light = 1;
		}

		if (select_light == 0) {
			light[0]->update();
		}
		else {
			light[1]->update();
		}

		mat4 light_proj = light[0]->projectionMatrix;
		mat4 light_view = light[0]->viewMatrix;
		// Task 3.5
		// Create the depth buffer
		depth_pass(light_view, light_proj, 0);

		light_proj = light[1]->projectionMatrix;
		light_view = light[1]->viewMatrix;
		//depth_pass(light_view, light_proj, 1);


		// Getting camera information
		camera->update();
		mat4 projectionMatrix = camera->projectionMatrix;
		mat4 viewMatrix = camera->viewMatrix;

		lighting_pass(viewMatrix, projectionMatrix);

		// Task 1.5
		// Rendering the scene from light's perspective when F1 is pressed
		/*/
		if (glfwGetKey(window, GLFW_KEY_F1) == GLFW_PRESS) {
			lighting_pass(light_view, light_proj);
		}
		else {
			// Render the scene from camera's perspective
			lighting_pass(viewMatrix, projectionMatrix);
		}
		//*/

		// Task 2.3:
		//renderDepthMap();


		glfwSwapBuffers(window);
		glfwPollEvents();
	} while (glfwGetKey(window, GLFW_KEY_ESCAPE) != GLFW_PRESS &&
		glfwWindowShouldClose(window) == 0);

}


void initialize() {
	// Initialize GLFW
	if (!glfwInit()) {
		throw runtime_error("Failed to initialize GLFW\n");
	}


	glfwWindowHint(GLFW_SAMPLES, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // To make MacOS happy
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


	// Open a window and create its OpenGL context
	window = glfwCreateWindow(W_WIDTH, W_HEIGHT, TITLE, NULL, NULL);
	if (window == NULL) {
		glfwTerminate();
		throw runtime_error(string(string("Failed to open GLFW window.") +
			" If you have an Intel GPU, they are not 3.3 compatible." +
			"Try the 2.1 version.\n"));
	}
	glfwMakeContextCurrent(window);

	// Start GLEW extension handler
	glewExperimental = GL_TRUE;

	// Initialize GLEW
	if (glewInit() != GLEW_OK) {
		glfwTerminate();
		throw runtime_error("Failed to initialize GLEW\n");
	}

	// Ensure we can capture the escape key being pressed below
	glfwSetInputMode(window, GLFW_STICKY_KEYS, GL_TRUE);

	// Hide the mouse and enable unlimited movement
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	// Set the mouse at the center of the screen
	glfwPollEvents();
	glfwSetCursorPos(window, W_WIDTH / 2, W_HEIGHT / 2);

	// Gray background color
	glClearColor(0.5f, 0.5f, 0.5f, 0.0f);

	// Enable depth test
	glEnable(GL_DEPTH_TEST);
	// Accept fragment if it closer to the camera than the former one
	glDepthFunc(GL_LESS);

	// Cull triangles which normal is not towards the camera
	// glEnable(GL_CULL_FACE);

	// enable texturing and bind the depth texture
	glEnable(GL_TEXTURE_2D);

	// Log
	logGLParameters();

	// Create camera
	camera = new Camera(window);

	// Task 1.1 Creating a light source
	// Creating a custom light 
	light[0] = new Light(window,
		vec4{ 1, 1, 1, 1 },
		vec4{ 1, 1, 1, 1 },
		vec4{ 1, 1, 1, 1 },
		vec3{ 2.0f, 30.0f, 20.0f },
		1000.0f
	);

	light[1] = new Light(window,
		vec4{ 1, 1, 1, 1 },
		vec4{ 1, 1, 1, 1 },
		vec4{ 1, 1, 1, 1 },
		vec3{ 10, 5, 5 },
		50.0f
	);
}

int main(void) {
	try {
		initialize();
		createContext();
		mainLoop();
		free();
	}
	catch (exception& ex) {
		cout << ex.what() << endl;
		getchar();
		free();
		return -1;
	}

	return 0;
}