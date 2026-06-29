#include"Light.h"
std::vector<std::shared_ptr<Light>> lights{};
Light::Light()
{
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);
	pos = { 0.0f,1.0f,10.0f };
	pow = { 1.0f,1.0f,1.0f };
	model = { 1.0 };
	view = { 1.0 };
	projection = { 1.0 };
	num_ver = 8;
	vertex = new float[num_ver * 3]
		{
				-0.5f, 0.5f, 0.5f,  //0
				0.5f, 0.5f, 0.5f,   //1
				0.5f, -0.5f, 0.5f,  //2
				-0.5f, -0.5f, 0.5f, //3

				-0.5f, 0.5f, -0.5f, //4
				0.5f, 0.5f, -0.5f,  //5
				0.5f, -0.5f, -0.5f, //6
				-0.5f, -0.5f, -0.5f //7

		};
	num_tri = 12;
	element = new unsigned int[num_tri * 3]
		{
				0, 2, 1,
				0, 2, 3,

				0, 5, 4,
				0, 5, 1,

				0, 7, 4,
				0, 7, 3,

				6, 4, 7,
				6, 4, 5,

				6, 1, 2,
				6, 1, 5,

				6, 3, 7,
				6, 3, 2

		};

}

void Light::Set_up_object()
{
	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER,VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 3 * num_ver, vertex,GL_STATIC_DRAW );
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * num_tri * 3, element, GL_STATIC_DRAW);
	
	unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader, 1, &lightVertexShaderSource, NULL);
	glCompileShader(vertexShader);

	GLint success = 0;
	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);

	if (!success)
	{
		GLint logLength = 0;
		glGetShaderiv(vertexShader, GL_INFO_LOG_LENGTH, &logLength);
		std::vector<char> log(logLength);
		glGetShaderInfoLog(vertexShader, logLength, NULL, log.data());
		std::cout << "Shader compile error: " << log.data() << std::endl;
	}

	unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader,1, &lightFragmentShaderSource, NULL);
	glCompileShader(fragmentShader);
	
	success = 0;
	glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		GLint logLength = 0;
		glGetShaderiv(fragmentShader, GL_INFO_LOG_LENGTH, &logLength);
		std::vector<char> log(logLength);
		glGetShaderInfoLog(fragmentShader, logLength, NULL, log.data());
		std::cout << "Shader compile error: " << log.data() << std::endl;
	}
	programShader = glCreateProgram();
	glAttachShader(programShader, vertexShader);
	glAttachShader(programShader, fragmentShader);
	glLinkProgram(programShader);
	GLint linkStatus = 0;
	glGetProgramiv(programShader, GL_LINK_STATUS, &linkStatus);
	if (!linkStatus)
	{
		GLint len = 0;
		glGetProgramiv(programShader, GL_INFO_LOG_LENGTH, &len);
		std::vector<char> log(len);
		glGetProgramInfoLog(programShader, len, NULL, log.data());
		std::cout << "Program link error:\n" << log.data() << std::endl;
	}
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
	
	glUseProgram(programShader);
	glBindVertexArray(VAO);
	glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,(sizeof(float))*3,(void*)0);
	glEnableVertexAttribArray(0);

	model = { 1.0f };
	view = camera.combined_mat;
	projection = glm::perspective(glm::radians(45.0f), (float)WIDTH / (float)HEIGHT, 0.1f, 100.0f);

	id_model = glGetUniformLocation(programShader, "model");
	glUniformMatrix4fv(id_model, 1, GL_FALSE, glm::value_ptr(model));

	id_view = glGetUniformLocation(programShader, "view");
	glUniformMatrix4fv(id_view, 1, GL_FALSE, glm::value_ptr(view));

	id_projection = glGetUniformLocation(programShader, "projection");
	glUniformMatrix4fv(id_projection, 1, GL_FALSE, glm::value_ptr(projection));

	id_lPow = glGetUniformLocation(programShader, "lPow");
}
void Light::Update_vertex()
{	
	glUseProgram(programShader);
	
	glUniform3fv(id_lPow, 1, glm::value_ptr(pow));
	model = glm::mat4(1.0f);
	model = glm::translate(model, pos);
	glUniformMatrix4fv(id_model, 1, GL_FALSE, glm::value_ptr(model));
	view =  camera.combined_mat;
	glUniformMatrix4fv(id_view, 1, GL_FALSE, glm::value_ptr(view));
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(float) * num_ver * 3, vertex);
}
void Light::In_loop()
{
	glBindVertexArray(VAO);
	Update_vertex();
	glDrawElements(GL_TRIANGLES,num_tri*3, GL_UNSIGNED_INT,0);
}
Light::~Light()
{
	delete[] vertex;
	delete[] element;
	glDeleteProgram(programShader);
	glDeleteBuffers(1,&EBO);
	glDeleteBuffers(1,&VBO);
	glDeleteVertexArrays(1, &VAO);
}