#include "../header/context.h"
#include "../header/renderer.h"
#include "../header/camera.h"
#include "../header/input.h"
#include "../header/entity.h"
#include "../header/types.h"
#include "../header/plcli.h"
#include "../header/frame_buffer.h"
#include "../header/frame_encoder.h"
#include "../header/input_rec.h"
#include <input_prot.h> 
#include <utility>
#include <cstdlib>
#include <cstdio>
#include <string>
#include <stdexcept>
#include <iostream>
#include <chrono>
#include <thread>

int main() {
    plContext PlContext;
    PlContext.get_GL_version();
    plFrame_buffer PlFrame_buffer(&PlContext);
    plRenderer PlRenderer(&PlContext, &PlFrame_buffer);
    plCamera PlCamera(&PlContext);
    plInput PlInput(&PlContext);
    plCli PlCli(&PlContext);
    PlFrame_buffer.initialize_frame_buffer(
        PlContext.screen_width,
        PlContext.screen_height
    );
    plFrame_encoder PlFrame_encoder(
        PlFrame_buffer.frame_buffer_width,
        PlFrame_buffer.frame_buffer_height,
        30
    );
    const char* client_ip = std::getenv("CLIENT_IP");
    PlFrame_encoder.start_stream(client_ip ? client_ip : "127.0.0.1", 5000);

    Entity cube(pl::cube_vertices, pl::cube_indices, true, false);
    cube.mesh.rgb_vertices = pl::rgb::cube_sample_color_orange;
    PlRenderer.generate_buffers(cube);
    PlRenderer.generate_objects(cube);
    cube.model.offset = glm::vec3(2.0, -0.8, -3.0);
    cube.model.rotation.y = 22;

    cube.material.set_material(
        ambient(1.0f, 0.5f, 0.31f),
        diffuse(1.0f, 0.5f, 0.31f),
        specular(0.5f, 0.5f, 0.5f),
        256.0f
    );

    Entity light(pl::cube_vertices, pl::cube_indices, true, true);
    light.is_simple = true;
    light.mesh.rgb_vertices = pl::rgb::cube_sample_color_white;
    light.model.offset = glm::vec3(0.0, 0.5, -2.5);
    light.model.scale = 0.5f;
    light.model.rotation.y = 4;
    PlRenderer.generate_buffers(light);
    PlRenderer.generate_objects(light);
    
    GLuint cube_shader;
	PlRenderer.generate_shader(
        cube_shader,
        "./shaders/v_simple_sample.glsl",
        "./shaders/f_simple_sample.glsl"
    );

    GLuint light_shader;
	PlRenderer.generate_shader(
        light_shader,
        "./shaders/v_simple_sample.glsl",
        "./shaders/f_simple_light_sample.glsl"
    );

    std::vector<std::pair<Entity, shader>> scene;
    scene.emplace_back(cube, cube_shader);
    scene.emplace_back(light, light_shader);

    const auto frame_duration = std::chrono::duration<double>(1.0 / 30.0);
    
    plInput_receiver PlInput_receiver(5002);
    std::uint8_t previous_keys = 0;

    while (!PlContext.end) {
        PlInput_receiver.receive_input();
        PlInput.handle_input(
            PlInput_receiver.get_keys(),
            PlInput_receiver.get_mouse_dx(),
            PlInput_receiver.get_mouse_dy()
        );
        PlRenderer.start_frame();
        PlRenderer.scene_render(scene);
        PlFrame_encoder.write_frame(
            PlFrame_buffer.capture_frame()
        );
        #if PL_SHOW_SERVER_WINDOW
            PlFrame_buffer.present_frame();
            PlContext.swap_window();
        #endif
    }
    PlFrame_buffer.destroy_frame_buffer();
	PlContext.dispose();
	return 0;
}