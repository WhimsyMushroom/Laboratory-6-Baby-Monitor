cmake_minimum_required(VERSION 3.13.1) set(MODEL_FOLDER ..) set(EI_SDK_FOLDER ../edge-impulse-sdk) if(NOT CMAKE_BUILD_EARLY_EXPANSION) MESSAGE("ESP-NN enabled.") add_definitions(-DEI_CLASSIFIER_TFLITE_ENABLE_ESP_NN=1) # enables ESP-NN optimizations by Espressif endif() OPTION(DEFINE_DEBUG "Build the project using debugging code" OFF) IF(DEFINE_DEBUG) MESSAGE("Adding Debug flag...") ADD_DEFINITIONS(-DDEBUG) SET(CMAKE_BUILD_TYPE Debug) MESSAGE("Build type is " ${CMAKE_BUILD_TYPE}) ENDIF(DEFINE_DEBUG) set(include_dirs ${MODEL_FOLDER} ${MODEL_FOLDER}/tflite-model ${MODEL_FOLDER}/model-parameters ${EI_SDK_FOLDER} ) include(${EI_SDK_FOLDER}/cmake/utils.cmake) RECURSIVE_FIND_FILE_EXCLUDE_DIR(SOURCE_FILES "../edge-impulse-sdk" "CMSIS" "*.cpp") RECURSIVE_FIND_FILE_EXCLUDE_DIR(MODEL_FILES "../tflite-model" "CMSIS" "*.cpp") RECURSIVE_FIND_FILE_EXCLUDE_DIR(CC_FILES "../edge-impulse-sdk" "CMSIS" "*.cc") RECURSIVE_FIND_FILE_EXCLUDE_DIR(S_FILES "../edge-impulse-sdk" "CMSIS" "*.s") RECURSIVE_FIND_FILE_EXCLUDE_DIR(C_FILES "../edge-impulse-sdk" "CMSIS" "*.c") list(APPEND SOURCE_FILES ${S_FILES}) list(APPEND SOURCE_FILES ${C_FILES}) list(APPEND SOURCE_FILES ${CC_FILES}) list(APPEND SOURCE_FILES ${MODEL_FILES}) idf_component_register(SRCS "main.cpp" "${SOURCE_FILES}" INCLUDE_DIRS "${include_dirs}" "../edge-impulse-sdk/porting/espressif/ESP-NN/include" "../edge-impulse-sdk/porting/espressif/ESP-NN/src/common" "../edge-impulse-sdk/porting/espressif/ESP-NN/tests/include" REQUIRES app_wifi esp_rainmaker inmp441) target_compile_options(${COMPONENT_LIB} PRIVATE -O3)
																5133 text cmake_minimum_required
																5134 text (
																5135 text VERSION
																5136 text 3
																5137 text .13.1
																5138 text )
																5139 text set
																5140 text (
																5141 text MODEL_FOLDER ..
																5142 text )
																5143 text set
																5144 text (
																5145 text EI_SDK_FOLDER ../edge-impulse-sdk
																5146 text )
																5147 text if
																5148 text (
																5149 text NOT CMAKE_BUILD_EARLY_EXPANSION
																5150 text )
																5151 text 
																5152 text MESSAGE
																5153 text (
																5154 text "ESP-NN enabled."
																5155 text )
																5156 text 
																5157 text add_definitions
																5158 text (
																5159 text -DEI_CLASSIFIER_TFLITE_ENABLE_ESP_NN=1
																5160 text )
																5161 text 
																5162 text # enables ESP-NN optimizations by Espressif
																5163 text endif
																5164 text (
																5165 text )
																5166 text OPTION
																5167 text (
																5168 text DEFINE_DEBUG
																5169 text 
																5170 text "Build the project using debugging code"
																5171 text OFF
																5172 text )
																5173 text IF
																5174 text (
																5175 text DEFINE_DEBUG
																5176 text )
																5177 text 
																5178 text MESSAGE
																5179 text (
																5180 text "Adding Debug flag..."
																5181 text )
																5182 text 
																5183 text ADD_DEFINITIONS
																5184 text (
																5185 text -DDEBUG
																5186 text )
																5187 text 
																5188 text SET
																5189 text (
																5190 text CMAKE_BUILD_TYPE Debug
																5191 text )
																5192 text 
																5193 text MESSAGE
																5194 text (
																5195 text "Build type is "
																5196 text ${CMAKE_BUILD_TYPE}
																5197 text )
																5198 text ENDIF
																5199 text (
																5200 text DEFINE_DEBUG
																5201 text )
																5202 text set
																5203 text (
																5204 text include_dirs
																5205 text ${MODEL_FOLDER}
																5206 text ${MODEL_FOLDER}/tflite-model
																5207 text ${MODEL_FOLDER}/model-parameters
																5208 text ${EI_SDK_FOLDER}
																5209 text )
																5210 text include
																5211 text (
																5212 text ${EI_SDK_FOLDER}/cmake/utils.cmake
																5213 text )
																5214 text RECURSIVE_FIND_FILE_EXCLUDE_DIR
																5215 text (
																5216 text SOURCE_FILES
																5217 text "../edge-impulse-sdk"
																5218 text 
																5219 text "CMSIS"
																5220 text 
																5221 text "*.cpp"
																5222 text )
																5223 text RECURSIVE_FIND_FILE_EXCLUDE_DIR
																5224 text (
																5225 text MODEL_FILES
																5226 text "../tflite-model"
																5227 text 
																5228 text "CMSIS"
																5229 text 
																5230 text "*.cpp"
																5231 text )
																5232 text RECURSIVE_FIND_FILE_EXCLUDE_DIR
																5233 text (
																5234 text CC_FILES
																5235 text "../edge-impulse-sdk"
																5236 text 
																5237 text "CMSIS"
																5238 text 
																5239 text "*.cc"
																5240 text )
																5241 text RECURSIVE_FIND_FILE_EXCLUDE_DIR
																5242 text (
																5243 text S_FILES
																5244 text "../edge-impulse-sdk"
																5245 text 
																5246 text "CMSIS"
																5247 text 
																5248 text "*.s"
																5249 text )
																5250 text RECURSIVE_FIND_FILE_EXCLUDE_DIR
																5251 text (
																5252 text C_FILES
																5253 text "../edge-impulse-sdk"
																5254 text 
																5255 text "CMSIS"
																5256 text 
																5257 text "*.c"
																5258 text )
																5259 text list
																5260 text (
																5261 text APPEND SOURCE_FILES ${S_FILES}
																5262 text )
																5263 text list
																5264 text (
																5265 text APPEND SOURCE_FILES ${C_FILES}
																5266 text )
																5267 text list
																5268 text (
																5269 text APPEND SOURCE_FILES ${CC_FILES}
																5270 text )
																5271 text list
																5272 text (
																5273 text APPEND SOURCE_FILES ${MODEL_FILES}
																5274 text )
																5275 text idf_component_register
																5276 text (
																5277 text SRCS
																5278 text "main.cpp"
																5279 text 
																5280 text "
																5281 text ${SOURCE_FILES}
																5282 text "
																5283 text INCLUDE_DIRS
																5284 text "
																5285 text ${include_dirs}
																5286 text "
																5287 text 
																5288 text "../edge-impulse-sdk/porting/espressif/ESP-NN/include"
																5289 text 
																5290 text "../edge-impulse-sdk/porting/espressif/ESP-NN/src/common"
																5291 text 
																5292 text "../edge-impulse-sdk/porting/espressif/ESP-NN/tests/include"
																5293 text REQUIRES app_wifi esp_rmaker inmp441
																5294 text )
																5295 text target_compile_options
																5296 text (
																5297 text ${COMPONENT_LIB} PRIVATE -O3
																5298 text )
														5299 text Use
														5300 text Control + Shift + m
														5301 text to toggle the
														5302 text tab
														5303 text key moving focus. Alternatively, use
														5304 text esc
														5305 text then
														5306 text tab
														5307 text to move to the next interactive element on the page.
									47 text field (edit)
							48 pane (region)
						49 tab Tab bar
							50 button Search tabs
