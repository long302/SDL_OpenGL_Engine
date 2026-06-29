#include "TestObject.h"
#include<random>


TestObject::TestObject()
{
	id++;

	int ran =std::rand()% 6;
	glm::vec3 tmp_vec{0.0f,0.0f,0.0f};

	switch (ran)
	{
	case 0:
		tmp_vec = glm::vec3(1.0f, 0.0f, 0.0f);
		break;
	case 1:

		tmp_vec = glm::vec3(0.0f, 1.0f, 0.0f);
		break;
	case 2:
		tmp_vec = glm::vec3(0.0f, 0.0f, 1.0f);
		break;
	case 3:
		tmp_vec = glm::vec3(-1.0f, 0.0f, 0.0f);
		break;
	case 4:
		tmp_vec = glm::vec3(0.0f, -1.0f, 0.0f);
		break;
	case 5:
		tmp_vec = glm::vec3(0.0f, 0.0f, -1.0f);
		break;

	}
	pos = pre_pos + tmp_vec;
	pre_pos = pos;
	Texture = new unsigned int[2];
	glGenVertexArrays(1, &mesh);
	glBindVertexArray(mesh);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);
	glGenTextures(2, Texture);

	num_ver = 4 * 6;

	m_vertical = new float[8 * num_ver]
		{
				//vertical		 //nomalVector		   //TextureCoord
				//0123
				-0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, //0
				0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, //1
				0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, //2
				-0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, //3
				//4567
				-0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f, //4
				0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f, //5
				0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f, //6
				-0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, //7
				//0154
				-0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, //0
				0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, //1
				0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, //5
				-0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, //4
				//1265
				0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, //1
				0.5f, -0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, //2
				0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, //6
				0.5f, 0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, //5
				//2376
				0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f, //2
				-0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, //3
				-0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, //7
				0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 1.0f, //6
				//3047
				-0.5f, -0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, //3
				-0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f, //0
				-0.5f, 0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f, //4
				-0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f //7
		};

	num_e = 6 * 2; //so tam giac
	m_element = new int[3 * num_e]
		{
				0, 1, 2,
				0, 3, 2,

				4, 5, 6,
				4, 7, 6,

				8, 9, 10,
				8, 11, 10,

				12, 13, 14,
				12, 15, 14,

				16, 17, 18,
				16, 19, 18,

				20, 21, 22,
				20, 23, 22,
		};
	
}

void TestObject::Set_up_object()
{
	glBindVertexArray(mesh);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, 8 * num_ver * sizeof(float), m_vertical, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, 3 * num_e * sizeof(int), m_element, GL_STATIC_DRAW);
	// Texture
	Texture[0] = LoadTexture("Image\\Texture.png");
	glBindTexture(GL_TEXTURE_2D, Texture[0]);
	glGenerateMipmap(GL_TEXTURE_2D);
	Texture[1] = LoadTexture("Image\\Texture2.png");
	glBindTexture(GL_TEXTURE_2D, Texture[1]);
	glGenerateMipmap(GL_TEXTURE_2D);

	//create & compile vertexshader
	unsigned int vertexShader{};
	vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
	glCompileShader(vertexShader);

	int success;
	char infoLog[512];
	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" <<
			infoLog << std::endl;
	}

	//create & compile fragmentshader
	unsigned int fragmentShader{};
	fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
	glCompileShader(fragmentShader);
	glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" <<
			infoLog << std::endl;
	}

	//Create program
	programShader = glCreateProgram();

	//link program
	glAttachShader(programShader, vertexShader);
	glAttachShader(programShader, fragmentShader);
	glLinkProgram(programShader);

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
	glUseProgram(programShader);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);
		
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);
	//uniform
	//:Texture
	unsigned int loc = glGetUniformLocation(programShader, "Texture_1");
	glUniform1i(loc, 0);
	loc = glGetUniformLocation(programShader, "Texture_2");
	glUniform1i(loc, 1);
	//:Matrix
	model = { 1.0f };
	view = camera.combined_mat;
	projection = glm::perspective(glm::radians(45.0f), (float)WIDTH / (float)HEIGHT,0.1f, 100.0f);

	id_model = glad_glGetUniformLocation(programShader, "model");
	glUniformMatrix4fv(id_model, 1, GL_FALSE, glm::value_ptr(model));

	id_view = glGetUniformLocation(programShader, "view");
	glUniformMatrix4fv(id_view, 1, GL_FALSE, glm::value_ptr(view));

	id_projection = glad_glGetUniformLocation(programShader, "projection");
	glUniformMatrix4fv(id_projection, 1, GL_FALSE, glm::value_ptr(projection));
	//:Attributes
	ambColor = glm::vec3(0.2f, 0.2f, 0.2f);
	id_lPow = glGetUniformLocation(programShader, "lPow[0]");
	id_lPos = glGetUniformLocation(programShader, "lPos[0]");
	id_cPos = glGetUniformLocation(programShader, "cPos");
	id_ambColor = glGetUniformLocation(programShader, "ambColor");
	glUniform1f(glGetUniformLocation(programShader, "shininess"), 4.0f);
	glUniform3fv(id_cPos,1,glm::value_ptr(camera.pos));
	glUniform3fv(id_ambColor,1,glm::value_ptr(ambColor));
}
void TestObject::Turn_around()
{
	around = true;
}

void  TestObject::Update_vertical()
{
	glUseProgram(programShader);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, Texture[0]);

	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, Texture[1]);
	if (around)
	{
		int t = std::rand() % 2;
		float tmp = 3.0f;
		switch (t)
		{
		case 0:
			angle_x += tmp;
			break;
		case 1:
			angle_y += tmp;
			break;
		}
		around = false;
	}
	model = glm::mat4(1.0f);
	model = glm::rotate(model, glm::radians(angle_x), glm::vec3(1, 0, 0));
	model = glm::rotate(model, glm::radians(angle_y), glm::vec3(0, 1, 0));
	model = glm::rotate(model, glm::radians(angle_z), glm::vec3(0, 0, 1));
	model = glm::translate(model, pos);
	glUniformMatrix4fv(id_model, 1, GL_FALSE, glm::value_ptr(model));
	view = camera.combined_mat;
	glUniformMatrix4fv(id_view, 1, GL_FALSE, glm::value_ptr(view));
	glm::vec3 tmp_1[20];
	glm::vec3 tmp_2[20];
	int count_1 = 0;
	int count_2 = 0;
	for (std::shared_ptr<Light> light : lights)
	{
		tmp_1[count_1++] = light->Get_pos();
		tmp_2[count_2++] = light->Get_pow();
	}
	glUniform3fv(id_lPos, count_1, glm::value_ptr(tmp_1[0]));
	glUniform3fv(id_lPow, count_2, glm::value_ptr(tmp_2[0]));
	glUniform3fv(id_cPos, 1, glm::value_ptr(camera.pos));
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferSubData(GL_ARRAY_BUFFER, 0, 8 * num_ver * sizeof(float), m_vertical);
}

void TestObject::In_loop()
{
	glBindVertexArray(mesh);
	Update_vertical();
	glDrawElements(GL_TRIANGLES, 3 * num_e, GL_UNSIGNED_INT, 0);
}

TestObject::~TestObject()
{
	glBindVertexArray(0);
	delete[] m_vertical;
	delete[] m_element;
	glDeleteProgram(programShader);
	glDeleteBuffers(2, Texture);
	glDeleteBuffers(1, &EBO);
	glDeleteBuffers(1, &VBO);
	glDeleteVertexArrays(1, &mesh);
}